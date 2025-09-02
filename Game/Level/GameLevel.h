#pragma once

#include "Level/Level.h"
#include "Utils/Timer.h"
#include "Math/Vector2.h"
#include "Interface/CanPlayer.h"

/*
* (풍선 - 다트)의 충돌 처리 (AABB)
* Monkey가 Balloon를 없애면 돈 1원씩 획득
* 게임 진행: 랜덤으로 1~3겹의 Balloon 생성
* 게임 종료: 기지 체력이 다 되면  게임 종료
* 게임 목표: 웨이브 클리어
*/

class Monkey;
class GameLevel : public Level
{
	RTTI_DECLARATIONS(GameLevel, Level)

public:
	GameLevel();
	~GameLevel();

	virtual void BeginPlay() override;
	virtual void Tick(float deltaTime) override;
	virtual void Render() override;

	// 플레이어가 타워를 세우려고 할 때 생성 가능한지 판단.
	bool CanCreateTowerInPlace(const Vector2& playerPosition);

	//bool canPlayer

	// 플레이어가 현재 위치에 타워가 있는지 확인할 때 사용하는 함수.
	Monkey* GetTowerInPosition(const Vector2& playerPosition);
	
	// 풍선 움직임
	//void BalloonMove();

	// 현재 위치에 타일이 있는지 반환하는 함수
	//const char* GetTileAt(float xPosition, float yPosition);
	const char* GetTileAt(int xPosition, int yPosition);

	// Menu로 가는 함수
	void GoToMenu();

	// 게임 클리어 확인 함수
	bool CheckGameClear();

private:
	// 맵파일 읽는 함수
	void ReadMapFile(const char* filename);

	// 풍선 스폰
	void SpawnBalloon(float deltaTime);

	// 타워의 풍선 감지.
	void DetectBalloons();

	// 다트와 풍선의 충돌처리
	void ProcessCollisionDartAndBallons();

	// 마지막 위치에 닿으면 Base 피 깎임.
	//void EndPop();



public:
	// 베이스 터진지 여부 
	bool isBaseRuined = false;

private:
	Timer enemySpawnTimer;

	const char* directionimage = "\0";

	int hp = 20;

	int money = 0;
};