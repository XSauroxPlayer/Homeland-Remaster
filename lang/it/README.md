# Italian translation

Our own translation of the game's texts (the earlier fan translation of Talk.smb is not used).

- `scripts/<Script>.txt`: the dialogues, books and quests, as blocks of `tools/lang.py`
  (`== NODE#k` a node's text, `== NODE>k` an answer). `python -I tools/lang.py check run it`
  checks them, `python -I tools/lang.py build run it` writes `run\Lang\it\*.smb`.
- `glossary.txt`: the names (items, spells, creatures, places, groups) used everywhere.

Style:
- The narrator speaks to the player with "tu" ("Ti avvicini...", "Vedi..."); people speak to
  the player with "tu"; the player and the people speak to kings, queens and lords with "voi"
  ("Vostra Altezza", "Vostra Maestà", "mio signore"). Old-fashioned fantasy register, plain and
  natural Italian, no modern slang; humour and puns are rendered, not translated word for word.
- Answers keep their form: `Look surprised and say, "..."` becomes `Fai una faccia sorpresa e
  dici: "..."`; a bare quote stays a bare quote.
- Punctuation as in the original: straight double quotes, `...`, `--`. Accented letters only
  from à á è é ì í ò ó ù ú À È É Ì Ò Ù (the font has those; "È" for capital è); no other
  special characters.
- Tokens stay: `$PLAYER`, `$DOG`, `$LINE` (new paragraph), `$CALL NODE`, `RANDOM_MESSAGE`.
  `$he`/`$his` may be dropped (Italian needs no pronoun there).
- Item names in the text are the glossary's; the game's commands keep the English names.
