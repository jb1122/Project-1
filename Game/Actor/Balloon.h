#pragma once

#include "Actor/Actor.h"
#include "Utils/Timer.h"

/*
* 길에 따라 이동
* 레이어 = 몇 겹 풍선인지
*/

// balloon 타입
static const char* balloonType[] =
{
	"o",
	"O",
	"o",
};

class Balloon : public Actor
{
	// 풍선 진행 방향
	enum class MoveDirection
	{
		NONE = 0,
		UP,
		DOWN,
		LEFT,
		RIGHT
	};

	RTTI_DECLARATIONS(Balloon, Actor)

public:
	Balloon(const char* image = "~0", const Vector2& position = Vector2(40, 0));
	~Balloon();

	virtual void Tick(float deltaTime) override;

	//Vector2 GetPosition() const;
	void SetPosition(const Vector2& pos);

private:
	// 이동방향
	MoveDirection direction = MoveDirection::NONE;
	
	float xPosition = 0;
	float yPosition = 0;

	// 속력
	float moveSpeed = 5.0f;

	// 타이머
	Timer timer;

	// 타이머 계산을 위한 변수
	// 경과시간 계산 변수
	float elapsedTime = 0.0f;

	// 목표 시간 값 (setTime, targetTime)
	float targetTime = 0.0f;

	// 몇 겹인지
	//int layer;

};