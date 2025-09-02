#include "Monkey.h"
#include "Balloon.h"
#include "Math/Color.h"
#include "Level/Level.h"
#include "Utils/Timer.h"
#include "Actor/Road.h"
#include "Actor/Dart.h"
#include <iostream>
#include <vector>

Monkey::Monkey(const char* image, const Vector2& position)
	: Actor(image, Color::Cyan, position)
{
	SetSortingOrder(5);
}

Monkey::~Monkey()
{
}

void Monkey::Tick(float deltaTime)
{
	super::Tick(deltaTime);
}

// 범위감지
void Monkey::Detect(const std::vector<Balloon*>& actors)
{
	Vector2 myPosition = Position();

	for (Balloon* balloon : actors)
	{
		Vector2 balloonPosition = balloon->Position();

		// [ 로직 ]
		// 가로 세로 3칸 감지
		// - 거리계산
		// - 풍선은 이미 받앗음
		// 감지됐다면 발사
		// - 발사d
				
		// 3칸 이내만 감지
		if (abs(balloonPosition.x - myPosition.x) > 3 || abs(balloonPosition.y - myPosition.y) > 3)
		{
			char debug[100] = {};
			sprintf_s(debug, 100, "diffX: %d, diffY: %d\n", abs(balloonPosition.x - myPosition.x), abs(balloonPosition.y - myPosition.y));
			continue;
		}
		
		//OutputDebugStringA("감지됨\n");

		//isFire = true;
		Fire();

		// 발사 공격속도 설정
		// - 감지되면 bool 변수가 true
		// - tick에서 timer를 이용해 규칙적인 공격속도로 Fire 호출 -> 발사되는 위치 입력
		// 해당 위치에 Balloon이 있는지 또 확인
		//for (Actor* inner : actors)
		//{
		//	Balloon* balloon = inner->As<Balloon>();
		//	if (!balloon) continue;
		//
		//	if (balloon->GetPosition() == balloonPosition)
		//	{
		//		Fire(); // 사방(좌, 우, 위, 아래)으로 발사
		//		return; // 하나만 감지하면 종료
		//	}
		//}
	}
}


// 다트 발사
void Monkey::Fire()
{
	//if (isFire == true)
	{	// 사방으로 발사
		Vector2 myPosition = Position();
		const std::vector<Vector2> directions =
		{
			Vector2(0, -1),  // 위
			Vector2(0, 1),   // 아래
			Vector2(-1, 0),  // 왼쪽
			Vector2(1, 0)    // 오른쪽
		};

		for (const Vector2& dir : directions)
		{
			owner->AddActor(new Dart(myPosition, dir));
		}

		//Vector2 dartPosition(position.x, position.y);
		//owner->AddActor(new Dart(dartPosition, directions));
	}
}

// 판매
int Monkey::Sell()
{
	// 타워를 제거하고, 타워의 가격을 반환.
	Destroy();
	return price;
}

// 타워 업그레이드
void Monkey::Upgrade(int grade)
{
	// 업그레이드 불가하면 함수 종료.
	if (!IsUpgradable())
	{
		return;
	}

	// 전달 받은 숫자 만큼 업그레이드 가능한 지 확인.
	if (CanUpgrade(grade))
	{
		this->grade += grade;
		
		switch (this->grade)
		{
		case 1:
			this->color = Color::Cyan;
			// 기본
			break;
		case 2:
			this->color = Color::Blue;
			// TODO 다트 2연발로 업글
			break;
		case 3:
			this->color = Color::Magenta;
			// TODO 스플래시로 업글

			break;
		}


		// todo 업그레이드에 따른 색상변화(이거 안됨)
		//if (grade == 2)
		//{
		//	this->color = Color::Cyan;
		//}
		//if (grade == 3)
		//{
		//	this->color = Color::Blue;
		//}
		OutputDebugStringA("타워가 업그레이드 되었습니다.\n");
	}
	else
	{
		char message[50] = {};
		sprintf_s(message, 50, "업그레이드 수치를 %d만큼 초과합니다.\n", (maxGrade - grade));
		OutputDebugStringA(message);
	}
}

// 타워 가격 반환
int Monkey::GetPrice() const
{
	return price;
}

// 타워 업그레이드 가능한지 여부
bool Monkey::IsUpgradable() const
{
	return grade < maxGrade;
}

// 타워 업그레이드 가능한지 여부
bool Monkey::CanUpgrade(int grade)
{
	return (this->grade + grade) <= maxGrade;
}