#pragma once
class Animator;
class Animation
{
public:
	// 생성자
	Animation(Animator* animator, Texture* tex, Vector2 lt, Vector2 size, Vector2 step,int count, float frameTime, bool loop = true);
public:
	//void (*m_test)(); // 함수 포인터
	void Update();
	void Render(HDC hdc);
	void Reset();
public:
	// 프레임 사이즈 
	Vector2 GetFrameSize() const { return m_size; }
	bool IsFinished() const { return m_finished; }
	void SetStartEvent(std::function<void()> fn) { m_startEvent = std::move(fn); }
	void SetEndEvent(std::function<void()> fn) { m_endEvent = std::move(fn); }
	void AddFrameEvent(int frame, std::function<void()> fn);
private:
	void EnterFrame(int frame);
	bool IsCurrent() const;
private:
	Animator* m_animator = nullptr;
	Texture* m_tex = nullptr;
	Vector2 m_lt = {}; // Left Top
	Vector2 m_size = {}; // 한칸사이즈
	Vector2 m_step = {};  // 다음칸
	int m_count = 1; // 몇개 칸
	float m_frameTime = 0.1f;
	int m_frameIndex = 0;
	float m_timer = 0.f;
	bool m_finished = false;
	bool m_loop = true;
	std::function<void()> m_startEvent;
	std::function<void()> m_endEvent;
	vector< std::function<void()>> m_frameEvents;
};

