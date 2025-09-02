#pragma once
#include <vector>
#include "Utils/Timer.h"
#include "Actor/Actor.h"

class Monkey : public Actor
{
	RTTI_DECLARATIONS(Monkey, Actor)
public:
	Monkey(const char* image, const Vector2& position);
	~Monkey();

	virtual void Tick(float deltaTime) override;

	// 범위 감지
	void Detect(const std::vector<class Balloon*>& actors);

	// 다트 발사
	void Fire();

	// 타워 판매 함수.
	int Sell();

	// 업그레이드
	void Upgrade(int grade);

	// 타워 가격 반환 함수.
	int GetPrice() const;

private:
	// 업그레이드 가능한지 확인하는 함수.
	bool IsUpgradable() const;

	// 전달한 수치만큼 업그레이드가 가능한지 확인.
	bool CanUpgrade(int grade);

private:

	// 원숭이 업글 단계
	int grade = 1;

	// 최대 업그레이드 단계.
	int maxGrade = 3;

	// 공속
	float attackSpeed = 5.0f;

	// 감지범위
	float detectingRange = 3.0f;

	// 타워 가격.
	int price = 100;

	// 타이머
	Timer timer;

	// 발사명령 여부 
	bool isFire = false;

	// 경과시간
	float elapsedTime = 0.0f;

	// 목표시간 값
	float targetTime = 3.0f;
};