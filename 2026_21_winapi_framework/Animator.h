#pragma once
#include "Component.h"
#include "Animation.h"
class Animator :
    public Component
{
public:
	void Update() override;
	void Render(HDC hdc) override;
public:
	void Play(const wstring& name);
	Animation* AddAnimation(const wstring& name, const wstring& texKey, Vector2 lt, Vector2 size, Vector2 step,
		int count, float frameTime, bool loop = true);
	Animation* FindAnimation(const wstring& name) const;
public:
	bool IsFinished() const
	{
		return m_cur != nullptr && m_cur->IsFinished();
	}
	Animation* GetCurrent() const { return m_cur; }
	Vector2 GetFrameSize() const
	{
		return m_cur != nullptr ? m_cur->GetFrameSize() : Vector2{};
	}
	void SetFlipX(bool flip) { m_flipX = flip; }      // 좌우 반전
	bool GetFlipX() const { return m_flipX; }
private:
	bool m_flipX = false;
	std::unordered_map<wstring, std::unique_ptr<Animation>> m_anims;
	Animation* m_cur = nullptr;   // 지금 클립
};

