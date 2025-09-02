#pragma once

#include "Actor/Actor.h"

/*
* 방향키로(상하좌우) 이동 가능
* 
* 스페이스 키로 타워 생성 <- 이게 생성 주체니까 여기서 monkey image struct 여기에
* - 종류는 랜덤으로 지정 -> 나중에 선택으로
* - 주의사항 1 -> 생성할 위치에 이미 타워가 있는지 확인해야 함.
* - 주의사항 2 - > 벽이랑 안 겹치게 설치
* - 커서 있는 칸이 가운데로 오게끔
* 
* P키로 타워 업그레이드 -> 1단계: 공격 2번, 2단계: 범위 증가, 3단계 공격 3번
* - 
*/

class Player : public Actor
{
	RTTI_DECLARATIONS(Player, Actor)

public:

	Player(const Vector2& position);
	~Player();

	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override; // 입력처리

	// 타워 설치, 업글, 판매
	void buildTower();
	void upgradeTower();
	void sellTower();

private:
	class CanPlayer* CanPlayerBuildInterface = nullptr;
	class CanPlayer* canPlayerMoveInterface = nullptr;
};