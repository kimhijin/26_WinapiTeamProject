#include "pch.h"
#include "Core.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "CollisionManager.h"
#include "SoundManager.h"
#include "SaveManager.h"
#include "WindowBump.h"

// 창이 늘어났을 때 바깥도 그릴 수 있게 백버퍼 사방에 두는 여유분 (게임 좌표)
static int GetBackMargin()
{
	return (int)std::ceil(WindowBump::MAX_BUMP / SCALE);
}

void Core::MainUpdate()
{
	Time::Update();
	Input::Update();
	// 게임 로직
	GET_SINGLE(SceneManager)->Update();
	// 물리: 쌓인 시간만큼 1/60초씩(흔한 물리들이 기본값 60)
	m_physicsAccum += fDT;                            
	while (m_physicsAccum >= FIXED_DT)
	{
		// 힘 -> 속도 -> 위치 (이걸 적분한다고 한다)
		GET_SINGLE(SceneManager)->FixedUpdate(FIXED_DT);   
		// 겹침 -> 밀어내기(Resolve) -> Enter/Stay/Exit
		GET_SINGLE(CollisionManager)->Update();            
		m_physicsAccum -= FIXED_DT;
	}
	// 지연이벤트 처리
	GET_SINGLE(SceneManager)->Flush();
	// 위에서 요청한 Sound요청 밑에서 받아주기
	GET_SINGLE(SoundManager)->Update();
}
bool Core::Init(HWND hWnd)
{
	//float f;
	//int* a = (int*)&f;

	// 각종 매니저라던가
	// 세팅값
	// input
	// delta time
	m_hWnd = hWnd;
	m_hDC = ::GetDC(m_hWnd);
	::SetStretchBltMode(m_hDC, COLORONCOLOR);

	Time::Init();
	GET_SINGLE(ResourceManager)->Init();
	GET_SINGLE(SoundManager)->Init();
	GET_SINGLE(SceneManager)->Init();
	GET_SINGLE(SaveManager)->Init();
	CreateBackBuffer();
	return true;
}
void Core::CleanUp()
{
	//m_gameScene.Release();
	GET_SINGLE(SceneManager)->Release();
	GET_SINGLE(SoundManager)->Release();
	GET_SINGLE(ResourceManager)->Release();
	GET_SINGLE(SaveManager)->OnSaveDatas();
	ReleaseBackBuffer();
	::ReleaseDC(m_hSubWnd, m_hSubDC);
	::ReleaseDC(m_hWnd, m_hDC);
}


void Core::ReleaseBackBuffer()
{
	::DeleteDC(m_hAlphaDC);
	::DeleteObject(m_hAlphaBit);

	::DeleteDC(m_hTempDC);
	::DeleteObject(m_hTempBit);

	::DeleteDC(m_hBackDC);
	::DeleteObject(m_hBackBit);
}
const Vector2 Core::GetCenterPoint() const
{
	RECT rect;
	::GetClientRect(m_hWnd, &rect);

	int x = (rect.right / SCALE) / 2;
	int y = (rect.bottom/SCALE) / 2;

	return { x,y };
}
void Core::CreateBackBuffer()
{
	int margin = GetBackMargin();
	m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH + margin * 2, WINDOW_HEIGHT + margin * 2);
	m_hBackDC = ::CreateCompatibleDC(m_hDC);
	::SelectObject(m_hBackDC, m_hBackBit);
	// 게임 좌표 (0,0) 이 백버퍼의 (margin, margin) 에 오게
	::SetViewportOrgEx(m_hBackDC, margin, margin, nullptr);

	m_hTempBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH, WINDOW_HEIGHT);
	m_hTempDC = ::CreateCompatibleDC(m_hDC);
	m_hOldTempBit = (HBITMAP)::SelectObject(m_hTempDC, m_hTempBit);

	m_hAlphaBit = ::CreateCompatibleBitmap(m_hDC, 1, 1);
	m_hAlphaDC = ::CreateCompatibleDC(m_hDC);
	m_hOldAlphaBit = (HBITMAP)::SelectObject(m_hAlphaDC, m_hAlphaBit);


	//// 멀티 윈도우 버전
	//m_hBackBit = ::CreateCompatibleBitmap(m_hDC, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT);
	//m_hBackDC = ::CreateCompatibleDC(m_hDC);
	//::SelectObject(m_hBackDC, m_hBackBit);
	//::SetViewportOrgEx(m_hBackDC, MAIN_OFFSET, 0, nullptr);
}

void Core::MainRender()
{
	//::SetWindowPos();
	//::MoveWindow();
	int margin = GetBackMargin();
	::PatBlt(m_hBackDC, -margin, -margin, WINDOW_WIDTH + margin * 2, WINDOW_HEIGHT + margin * 2, WHITENESS); // 값 채울때
	GET_SINGLE(SceneManager)->Render(m_hBackDC);
	// 카메라 쉐이크가 옮긴 기준점을 원래대로
	::SetViewportOrgEx(m_hBackDC, margin, margin, nullptr);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);

	// 창이 늘어난 만큼 백버퍼에서 더 넓게 잘라서 창 전체에 그린다
	const RECT& bump = WindowBump::GetBump();
	int srcX = -bump.left / SCALE;
	int srcY = -bump.top / SCALE;
	int srcW = WINDOW_WIDTH + (bump.left + bump.right) / SCALE;
	int srcH = WINDOW_HEIGHT + (bump.top + bump.bottom) / SCALE;
	::StretchBlt(m_hDC, 0, 0, srcW * SCALE, srcH * SCALE,
				m_hBackDC, srcX, srcY, srcW, srcH, SRCCOPY);
	
	//::PatBlt(m_hBackDC, -MAIN_OFFSET, 0, WINDOW_WIDTH + MAIN_OFFSET, WINDOW_HEIGHT, WHITENESS); // 값 채울때
	//GET_SINGLE(SceneManager)->Render(m_hBackDC);
	//::BitBlt(m_hDC, 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, m_hBackDC, 0, 0, SRCCOPY);
	//::BitBlt(m_hSubDC , 0, 0, SUB_WIDTH, WINDOW_HEIGHT, m_hBackDC, -MAIN_OFFSET, 0, SRCCOPY);

	//::Patblt(); // 색칠할때
	//::Bitblt(); // 그냥 옮길때
	//::TransparentBlt(); // 색 뺄떄 + 누끼
	//::StretchBlt(); // 확대 축소, 반전(flip)
	//::PlgBlt(); // 회전 + 마스크
	//::AlphaBlend(); // 알파값 조절할때
}






void Core::GameLoop()
{
	MainUpdate();
	//
	MainRender();	
}



