#pragma once
#include "Component.h"
enum class ColliderType
{
	Box, Circle, ReverseBox
};

class Collider : public Component
{
protected:
	Collider(ColliderType type); // 타입받아서 생성
	~Collider();
public:
	void Render(HDC hdc) override;
public:
	ColliderType GetType() const { return m_type; }
	// owner 중심에서 얼마나 떨어졌나
	void SetOffset(Vector2 offset) { m_offset = offset; }
	// owner 위치 + offset
	Vector2 GetCenter() const;
	// owner 각도
	float GetAngle() const;
	UINT GetId() const { return m_id; }
	void AddTouch(int delta) { m_touchCount += delta; }
	static void ToggleShow() { m_show = !m_show; }
	void SetTrigger(bool trigger) { m_trigger = trigger; }
	bool IsTrigger() const { return m_trigger; }
	virtual bool IsPointInside(Vector2 point) = 0;
	// point 쪽 표면의 바깥 방향 법선 (길이 1)
	virtual Vector2 GetNormal(Vector2 point) const = 0;	
public:
	void SetRatio(int ratio) { m_ratio = ratio; }
protected:
	UINT m_ratio = 1;
private:
	bool m_trigger = false;
	int m_touchCount = 0;
	UINT m_id;
	inline static bool m_show = false;
	inline static UINT m_nextId = 0;
	ColliderType m_type;
	Vector2 m_offset;
};

