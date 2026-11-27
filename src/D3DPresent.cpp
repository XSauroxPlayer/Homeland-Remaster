// D3DPresent.cpp : shows SoftDraw's frames with Direct3D 11. See D3DPresent.h.

#include "stdafx.h"
#include "D3DPresent.h"

#include <d3d11.h>
#include <dxgi1_2.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <vector>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;

namespace {

// A triangle that covers the viewport, and the sharp bilinear filter: inside
// a logical pixel the colour is flat, and over the last part of it (less than
// one window pixel wide) it blends into the next one.
const char g_szShader[] =
	"cbuffer Frame : register(b0) { float2 texSize; float2 scale; };\n"
	"Texture2D tex : register(t0);\n"
	"SamplerState smp : register(s0);\n"
	"void vs( uint id : SV_VertexID, out float4 pos : SV_Position, out float2 uv : TEXCOORD ) {\n"
	"	uv = float2( (id << 1) & 2, id & 2 );\n"
	"	pos = float4( uv * float2( 2, -2 ) + float2( -1, 1 ), 0, 1 );\n"
	"}\n"
	"float4 ps( float4 pos : SV_Position, float2 uv : TEXCOORD ) : SV_Target {\n"
	"	float2 texel = uv * texSize;\n"
	"	float2 flat = max( 0.5 - 0.5 / scale, 0 );\n"
	"	float2 d = frac( texel ) - 0.5;\n"
	"	float2 f = (d - clamp( d, -flat, flat )) * scale + 0.5;\n"
	"	return float4( tex.Sample( smp, (floor( texel ) + f) / texSize ).rgb, 1 );\n"
	"}\n";

struct FrameConstants {
	float texSize[2];
	float scale[2];
};

struct State {
	bool bOff = false;               // Direct3D can't be used: GDI from now on
	HWND hWnd = NULL;
	ComPtr<ID3D11Device> dev;
	ComPtr<ID3D11DeviceContext> ctx;
	ComPtr<IDXGISwapChain1> swap;
	ComPtr<ID3D11RenderTargetView> rtv;
	UINT uBufW = 0, uBufH = 0;
	ComPtr<ID3D11VertexShader> vs;
	ComPtr<ID3D11PixelShader> ps;
	ComPtr<ID3D11SamplerState> smp;
	ComPtr<ID3D11Buffer> cb;
	bool b565 = false;               // the GPU samples RGB565 textures
	ComPtr<ID3D11Texture2D> tex;
	ComPtr<ID3D11ShaderResourceView> srv;
	DWORD dwTexW = 0, dwTexH = 0, dwTexBpp = 0;
	std::vector<DWORD> conv;         // a 16-bit frame as 32-bit, when RGB565 can't be sampled
};
State g;

void Release() {
	if (g.ctx) g.ctx->ClearState();
	const bool bOff = g.bOff;
	g = State();
	g.bOff = bOff;
}

ComPtr<ID3DBlob> Compile( const char *szEntry, const char *szTarget ) {
	ComPtr<ID3DBlob> code, errors;
	if (FAILED( ::D3DCompile( g_szShader, sizeof(g_szShader) - 1, "D3DPresent", NULL, NULL,
		szEntry, szTarget, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors ) )) return NULL;
	return code;
}

bool Init( HWND hWnd ) {
	const D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
	if (FAILED( ::D3D11CreateDevice( NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, D3D11_CREATE_DEVICE_BGRA_SUPPORT,
		levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, &g.dev, NULL, &g.ctx ) )) return false;

	ComPtr<IDXGIDevice> dxgiDev;
	ComPtr<IDXGIAdapter> adapter;
	ComPtr<IDXGIFactory2> factory;
	if (FAILED( g.dev.As( &dxgiDev ) ) || FAILED( dxgiDev->GetAdapter( &adapter ) )
		|| FAILED( adapter->GetParent( IID_PPV_ARGS( &factory ) ) )) return false;

	DXGI_SWAP_CHAIN_DESC1 sd = {};
	sd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	sd.SampleDesc.Count = 1;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.BufferCount = 2;
	sd.Scaling = DXGI_SCALING_STRETCH;
	sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	if (FAILED( factory->CreateSwapChainForHwnd( g.dev.Get(), hWnd, &sd, NULL, NULL, &g.swap ) )) {
		sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;   // before Windows 10
		if (FAILED( factory->CreateSwapChainForHwnd( g.dev.Get(), hWnd, &sd, NULL, NULL, &g.swap ) )) return false;
	}
	// the game window handles its own size and has no Alt+Enter
	factory->MakeWindowAssociation( hWnd, DXGI_MWA_NO_WINDOW_CHANGES | DXGI_MWA_NO_ALT_ENTER );

	ComPtr<ID3DBlob> vsCode = Compile( "vs", "vs_4_0" ), psCode = Compile( "ps", "ps_4_0" );
	if (!vsCode || !psCode
		|| FAILED( g.dev->CreateVertexShader( vsCode->GetBufferPointer(), vsCode->GetBufferSize(), NULL, &g.vs ) )
		|| FAILED( g.dev->CreatePixelShader( psCode->GetBufferPointer(), psCode->GetBufferSize(), NULL, &g.ps ) ))
		return false;

	D3D11_SAMPLER_DESC smp = {};
	smp.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	smp.AddressU = smp.AddressV = smp.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	smp.MaxLOD = D3D11_FLOAT32_MAX;
	D3D11_BUFFER_DESC bd = {};
	bd.ByteWidth = sizeof(FrameConstants);
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	if (FAILED( g.dev->CreateSamplerState( &smp, &g.smp ) ) || FAILED( g.dev->CreateBuffer( &bd, NULL, &g.cb ) ))
		return false;

	UINT uSupport = 0;
	const UINT uNeeded = D3D11_FORMAT_SUPPORT_TEXTURE2D | D3D11_FORMAT_SUPPORT_SHADER_SAMPLE;
	g.b565 = SUCCEEDED( g.dev->CheckFormatSupport( DXGI_FORMAT_B5G6R5_UNORM, &uSupport ) )
		&& (uSupport & uNeeded) == uNeeded;
	g.hWnd = hWnd;
	return true;
}

// The swap chain's buffers follow the client area.
bool SizeBuffers( UINT w, UINT h ) {
	if (g.rtv && w == g.uBufW && h == g.uBufH) return true;
	g.rtv.Reset();
	g.ctx->OMSetRenderTargets( 0, NULL, NULL );
	ComPtr<ID3D11Texture2D> back;
	if (FAILED( g.swap->ResizeBuffers( 0, w, h, DXGI_FORMAT_UNKNOWN, 0 ) )
		|| FAILED( g.swap->GetBuffer( 0, IID_PPV_ARGS( &back ) ) )
		|| FAILED( g.dev->CreateRenderTargetView( back.Get(), NULL, &g.rtv ) )) return false;
	g.uBufW = w;  g.uBufH = h;
	return true;
}

bool SizeTexture( DWORD w, DWORD h, DWORD bpp ) {
	if (g.srv && w == g.dwTexW && h == g.dwTexH && bpp == g.dwTexBpp) return true;
	g.srv.Reset();  g.tex.Reset();
	D3D11_TEXTURE2D_DESC td = {};
	td.Width = w;  td.Height = h;
	td.MipLevels = td.ArraySize = 1;
	td.Format = (bpp == 16 && g.b565) ? DXGI_FORMAT_B5G6R5_UNORM : DXGI_FORMAT_B8G8R8A8_UNORM;
	td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	if (FAILED( g.dev->CreateTexture2D( &td, NULL, &g.tex ) )
		|| FAILED( g.dev->CreateShaderResourceView( g.tex.Get(), NULL, &g.srv ) )) return false;
	g.dwTexW = w;  g.dwTexH = h;  g.dwTexBpp = bpp;
	return true;
}

void Upload( const void *pBits, LONG lPitch, DWORD w, DWORD h, DWORD bpp ) {
	if (bpp == 32 || g.b565) {
		g.ctx->UpdateSubresource( g.tex.Get(), 0, NULL, pBits, lPitch, 0 );
		return;
	}
	g.conv.resize( (size_t) w * h );
	DWORD *pOut = &g.conv[0];
	for (DWORD y = 0; y < h; y++) {
		const WORD *pRow = (const WORD *) ((const BYTE *) pBits + (size_t) lPitch * y);
		for (DWORD x = 0; x < w; x++) {
			const DWORD p = pRow[x], r = (p >> 11) & 31, gr = (p >> 5) & 63, b = p & 31;
			*pOut++ = ((r << 3 | r >> 2) << 16) | ((gr << 2 | gr >> 4) << 8) | (b << 3 | b >> 2);
		}
	}
	g.ctx->UpdateSubresource( g.tex.Get(), 0, NULL, &g.conv[0], w * 4, 0 );
}

bool Draw( HWND hWnd, const void *pBits, LONG lPitch, DWORD w, DWORD h, DWORD bpp, const RECT &rcView ) {
	if (g.hWnd != hWnd) {
		Release();
		if (!Init( hWnd )) return false;
	}
	RECT rc;
	::GetClientRect( hWnd, &rc );
	if (rc.right <= 0 || rc.bottom <= 0) return true;
	if (!SizeBuffers( rc.right, rc.bottom ) || !SizeTexture( w, h, bpp )) return false;
	Upload( pBits, lPitch, w, h, bpp );

	const float vw = (float) (rcView.right - rcView.left), vh = (float) (rcView.bottom - rcView.top);
	D3D11_MAPPED_SUBRESOURCE map;
	if (FAILED( g.ctx->Map( g.cb.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map ) )) return false;
	FrameConstants *pC = (FrameConstants *) map.pData;
	pC->texSize[0] = (float) w;  pC->texSize[1] = (float) h;
	pC->scale[0] = vw / w;  pC->scale[1] = vh / h;
	g.ctx->Unmap( g.cb.Get(), 0 );

	const float black[4] = { 0, 0, 0, 1 };
	g.ctx->OMSetRenderTargets( 1, g.rtv.GetAddressOf(), NULL );
	g.ctx->ClearRenderTargetView( g.rtv.Get(), black );
	const D3D11_VIEWPORT vp = { (float) rcView.left, (float) rcView.top, vw, vh, 0, 1 };
	g.ctx->RSSetViewports( 1, &vp );
	g.ctx->IASetInputLayout( NULL );
	g.ctx->IASetPrimitiveTopology( D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST );
	g.ctx->VSSetShader( g.vs.Get(), NULL, 0 );
	g.ctx->PSSetShader( g.ps.Get(), NULL, 0 );
	g.ctx->PSSetShaderResources( 0, 1, g.srv.GetAddressOf() );
	g.ctx->PSSetSamplers( 0, 1, g.smp.GetAddressOf() );
	g.ctx->PSSetConstantBuffers( 0, 1, g.cb.GetAddressOf() );
	g.ctx->Draw( 3, 0 );

	const HRESULT hr = g.swap->Present( 1, 0 );
	// a lost device (driver update, GPU reset) is made again on the next frame
	if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) Release();
	return true;
}

}

namespace D3DPresent {

bool Show( HWND hWnd, const void *pBits, LONG lPitch, DWORD w, DWORD h, DWORD bpp, const RECT &rcView ) {
	static bool bChecked = false;
	if (!bChecked) {
		bChecked = true;
		char sz[8];
		DWORD n = ::GetEnvironmentVariableA( "HOMELAND_PRESENT", sz, sizeof(sz) );
		if (n > 0 && n < sizeof(sz) && _stricmp( sz, "gdi" ) == 0) g.bOff = true;
	}
	if (g.bOff || (bpp != 16 && bpp != 32) || w == 0 || h == 0) return false;
	if (Draw( hWnd, pBits, lPitch, w, h, bpp, rcView )) return true;
	Release();
	g.bOff = true;
	return false;
}

void Shutdown() {
	Release();
}

}
