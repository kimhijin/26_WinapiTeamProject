#include "pch.h"
#include "Texture.h"
#include "Core.h"
namespace Utils
{
	void DrawTexture(HDC hdc, const Texture* tex, Vector2 pos, Vector2 size, bool flipX)
	{
		if (tex == nullptr)
			return;
		RECT rt = MakeRect(pos, size);
		::TransparentBlt(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
			tex->GetTextureDC(flipX), 0, 0, tex->GetWidth(), tex->GetHeight(), RGB(255, 0, 255));
	}
	void DrawTextureRotated(HDC hdc, const Texture* tex, Vector2 pos, Vector2 size, float deg)
	{
		if (tex == nullptr)
			return;
		if (deg == 0.f)
		{
			DrawTexture(hdc, tex, pos, size);
			return;
		}
		float rad = DegToRad(deg);
		Vector2 halfSize = size / 2.f;
		Vector2 lt = pos + Vector2{ -halfSize.x, -halfSize.y }.Rotated(rad);
		Vector2 rt = pos + Vector2{ halfSize.x, -halfSize.y }.Rotated(rad);
		Vector2 lb = pos + Vector2{ -halfSize.x, halfSize.y }.Rotated(rad);

		POINT points[3] = { {(LONG)lt.x, (LONG)lt.y}, {(LONG)rt.x, (LONG)rt.y},{(LONG)lb.x, (LONG)lb.y} };

		//// 해결방법 1
		if (points[0].y == points[1].y && points[0].x == points[2].x)
			points[2].x += 1;
		::PlgBlt(hdc, points, tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(),
			tex->GetMask(), 0, 0);

		//// 해결방법 2
		//HDC temp = GET_SINGLE(Core)->GetTempDC();
		//RECT r = MakeRect(pos, size);                    
		//int w = r.right - r.left;
		//int h = r.bottom - r.top;
		//HBRUSH magenta = ::CreateSolidBrush(RGB(255, 0, 255));
		//HBRUSH oldBrush = (HBRUSH)::SelectObject(temp, magenta);
		//::PatBlt(temp, r.left, r.top, w, h, PATCOPY);

		//::PlgBlt(temp, points, tex->GetTextureDC(), 0, 0, tex->GetWidth(), tex->GetHeight(),
		//	nullptr, 0, 0);
		//::TransparentBlt(hdc, r.left, r.top, w, h,
		//	temp, r.left, r.top, w, h, RGB(255, 0, 255));
		//::DeleteObject(magenta);

	}
	void DrawAlpha(HDC hdc, Vector2 pos, Vector2 size, COLORREF color, BYTE alpha)
	{
		// alphablend: 원래 있던 색을 읽어서 섞는 방식
		HDC alphaDC = GET_SINGLE(Core)->GetAlphaDC();
		::SetPixel(alphaDC, 0, 0, color);
		RECT rt = MakeRect(pos, size);
		//AC_SRC_ALPHA
		BLENDFUNCTION bf = {AC_SRC_OVER, 0, alpha, 0};
		::AlphaBlend(hdc, rt.left, rt.top, rt.right - rt.left, rt.bottom - rt.top,
			alphaDC, 0,0, 1,1, bf);
	}
	void DrawTextureAlpha(HDC hdc, const Texture* tex, Vector2 pos, Vector2 size, BYTE alpha)
	{
		if (tex == nullptr)
			return;
		HDC tempDC = GET_SINGLE(Core)->GetTempDC();
		//::PatBlt(tempDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITENESS);
		RECT rt = MakeRect(pos, size);
		int w = rt.right -  rt.left;
		int h = rt.bottom - rt.top;

		::BitBlt(tempDC, 0,0, w,h, hdc, rt.left, rt.top, SRCCOPY);

		// 색깔 뺄 수 있게 돼요.
		::TransparentBlt(tempDC, 0,0,w,h,
			tex->GetTextureDC(),0,0, tex->GetWidth(), tex->GetHeight(),
			RGB(255,0,255));
		BLENDFUNCTION bf = {AC_SRC_OVER, 0, alpha, 0 };
		//// 알파값 조절
		::AlphaBlend(hdc, rt.left, rt.top, w, h,
					tempDC, 0,0, w, h, bf);
	}

	void DrawArc(HDC hdc, Vector2 center, float radius, float startRad, float sweepRad,
		COLORREF color, int width)
	{
		if (sweepRad <= 0.01f)
			return;

		HPEN pen = ::CreatePen(PS_SOLID, width, color);
		HPEN oldPen = (HPEN)::SelectObject(hdc, pen);
		{
			GDISelector brush(hdc, BrushType::Hollow);
			Vector2 size = { radius * 2.f, radius * 2.f };

			if (sweepRad >= 2.f * PI)
			{
				DrawEllipse(hdc, center, size);  
			}
			else
			{
				RECT rt = MakeRect(center, size);
				Vector2 s = center + Vector2::FromAngle(startRad) * radius * 2;
				Vector2 e = center + Vector2::FromAngle(startRad + sweepRad)* radius * 2;

				::SetArcDirection(hdc, AD_CLOCKWISE);
				::Arc(hdc, rt.left, rt.top, rt.right, rt.bottom,
					(int)s.x, (int)s.y, (int)e.x, (int)e.y);
			}
		}
		::SelectObject(hdc, oldPen);
		::DeleteObject(pen);
	}

	fs::path CalcOutPath()
	{
		wchar_t pathBuf[MAX_PATH] = {};
		GetModuleFileName(nullptr, pathBuf, MAX_PATH);
		return fs::path(pathBuf).parent_path().parent_path();
	}
	static fs::path outputPath = CalcOutPath();
	const fs::path& GetOutputPath()
	{
		return outputPath;
	}
}
