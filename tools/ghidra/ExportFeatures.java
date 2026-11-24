// Export per-function features for binary diffing: one JSON object per line.
//   {"a": entry, "n": name, "size": bytes, "calls": [targets in order],
//    "imm": [immediate scalars], "off": [displacements off non-stack registers], "str": [strings referenced],
//    "flt": [float/double constants read from memory]}
// Usage (headless): -postScript ExportFeatures.java <output.jsonl>
// @category Homeland
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.lang.OperandType;
import ghidra.program.model.lang.Register;
import ghidra.program.model.scalar.Scalar;
import ghidra.program.model.symbol.RefType;
import ghidra.program.model.symbol.Reference;

import java.io.PrintWriter;

public class ExportFeatures extends GhidraScript {
    private static String esc(String s) {
        StringBuilder b = new StringBuilder("\"");
        for (char c : s.toCharArray()) {
            if (c == '"' || c == '\\') b.append('\\').append(c);
            else if (c < 0x20 || c > 0x7e) b.append(String.format("\\u%04x", (int) c));
            else b.append(c);
        }
        return b.append('"').toString();
    }

    @Override
    protected void run() throws Exception {
        String out = getScriptArgs()[0];
        Listing listing = currentProgram.getListing();
        Memory mem = currentProgram.getMemory();
        long imageLo = currentProgram.getMinAddress().getOffset();
        long imageHi = currentProgram.getMaxAddress().getOffset();
        int n = 0;
        try (PrintWriter w = new PrintWriter(out, "UTF-8")) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                if (f.isThunk() || f.isExternal()) continue;
                StringBuilder calls = new StringBuilder(), imm = new StringBuilder(),
                        str = new StringBuilder(), flt = new StringBuilder(),
                        off = new StringBuilder();
                for (Instruction ins : listing.getInstructions(f.getBody(), true)) {
                    String mn = ins.getMnemonicString();
                    for (Reference r : ins.getReferencesFrom()) {
                        Address to = r.getToAddress();
                        if (!to.isMemoryAddress()) continue;
                        RefType t = r.getReferenceType();
                        if (t.isCall()) {
                            Function g = getFunctionAt(to);
                            if (g != null && g.isThunk()) g = g.getThunkedFunction(true);
                            String name = g == null ? to.toString() : (g.isExternal() ? g.getName() : g.getEntryPoint().toString());
                            calls.append(calls.length() > 0 ? "," : "").append(esc(name));
                        } else if (t.isData()) {
                            Data d = listing.getDataAt(to);
                            if (d != null && d.hasStringValue()) {
                                str.append(str.length() > 0 ? "," : "").append(esc(String.valueOf(d.getValue())));
                            } else if (mn.startsWith("F") || mn.contains("SS") || mn.contains("SD")) {
                                // x87/SSE operand read from memory: record its value
                                int size = 0;
                                String ops = ins.toString();
                                if (ops.contains("qword")) size = 8;
                                else if (ops.contains("dword")) size = 4;
                                String v = null;
                                try {
                                    if (size == 8) v = String.valueOf(Double.longBitsToDouble(mem.getLong(to)));
                                    else if (size == 4) v = String.valueOf(Float.intBitsToFloat(mem.getInt(to)));
                                } catch (Exception e) { /* unreadable */ }
                                if (v != null && !v.contains("N") && !v.contains("I"))  // no NaN/Infinity in JSON
                                    flt.append(flt.length() > 0 ? "," : "").append(v);
                            }
                        }
                    }
                    for (int i = 0; i < ins.getNumOperands(); i++) {
                        int type = ins.getOperandType(i);
                        boolean dynamic = OperandType.isDynamic(type);
                        boolean stack = false;
                        for (Object o : ins.getOpObjects(i)) {
                            if (o instanceof Register) {
                                String r = ((Register) o).getName();
                                if (r.equals("ESP") || r.equals("EBP")) stack = true;
                            }
                        }
                        for (Object o : ins.getOpObjects(i)) {
                            if (!(o instanceof Scalar)) continue;
                            long v = ((Scalar) o).getSignedValue();
                            long u = ((Scalar) o).getUnsignedValue();
                            if (u >= imageLo && u <= imageHi) continue;  // an address
                            if (!dynamic) imm.append(imm.length() > 0 ? "," : "").append(v);
                            else if (!stack) off.append(off.length() > 0 ? "," : "").append(v);
                        }
                    }
                }
                w.printf("{\"a\":\"%s\",\"n\":%s,\"size\":%d,\"calls\":[%s],\"imm\":[%s],\"off\":[%s],\"str\":[%s],\"flt\":[%s]}%n",
                        f.getEntryPoint(), esc(f.getName()), f.getBody().getNumAddresses(),
                        calls, imm, off, str, flt);
                n++;
            }
        }
        println("exported " + n + " functions");
    }
}
