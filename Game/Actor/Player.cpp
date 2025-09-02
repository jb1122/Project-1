#include <iostream>

#include "Player.h"
#include "Game/Game.h"
#include "Input.h"
#include "Level/Level.h"
#include "Actor/Monkey.h"
#include "Utils/Utils.h"
#include "Level/GameLevel.h"
#include "Engine.h"
#include "Interface/CanPlayer.h"

// 타워 종류
static const char* monkeyType[] =
{
	// 기능으로 구분
	"A", // 단발
	"B", // 관통
	"C", // 광역
	"D", // 스플래시
	"W", // 넉백
	"X", // 스턴
	"Y", // 슬로우
	"Z", // 공속 버프
};

Player::Player(const Vector2& position)
	: Actor("O", Color::Magenta, position)
{
	SetSortingOrder(4);
}

Player::~Player()
{
}

void Player::BeginPlay()
{
	super::BeginPlay();

	// 인터페이스 얻어오기
	Level* owner = GetOwner();
	if (GetOwner())
	{
		canPlayerMoveInterface = dynamic_cast<CanPlayer*>(GetOwner());

		if (!canPlayerMoveInterface)
		{
			std::cout << "Cannot cast owner level to ICanPlayerMove.\n";
		}
	}
}

void Player::Tick(float deltaTime) // 입력처리
{
	super::Tick(deltaTime);

	// MenuLevel 이동
	if (Input::Get().GetKeyDown(VK_ESCAPE))
	{
		Game::Get().ToggleMenu();
		return;
	}

	// 커서 이동
	if (Input::Get().GetKeyDown(VK_LEFT))
	{
		Vector2 position = Position();
		position.x -= 1;
		SetPosition(position);
	}
	if (Input::Get().GetKeyDown(VK_RIGHT))
	{
		Vector2 position = Position();
		position.x += 1;
		SetPosition(position);
	}
	if (Input::Get().GetKeyDown(VK_UP))
	{
		Vector2 position = Position();
		position.y -= 1;
		SetPosition(position);
	}
	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		Vector2 position = Position();
		position.y += 1;	
		SetPosition(position);
	}

	// 타워 설치 명령
	if (Input::Get().GetKeyDown(VK_SPACE))
	{
		// 게임 레벨로 형변환.
		GameLevel* gameLevel = owner->As<GameLevel>();

		// null 확인 && 현재 위치에서 타워 설치 가능한지 확인.
		if (gameLevel && gameLevel->CanCreateTowerInPlace(position))
		{
			buildTower();
		}
		else
		{
			OutputDebugStringA("타워를 설치할 수 없습니다.\n");
		}
	}

	// 타워 업그레이드 명령
	if (Input::Get().GetKeyDown(VK_LCONTROL))
	{
		GameLevel* gameLevel = owner->As<GameLevel>();
		if (gameLevel)
		{
			Monkey* monkey = gameLevel->GetTowerInPosition(position);
			if (monkey)
			{
				monkey->Upgrade(1);
			}
			else
			{
				OutputDebugStringA("이 위치에 타워가 없어 업그레이드가 불가능합니다.\n");
			}
		}
	}

	// 타워 판매(제거) 명령
	if (Input::Get().GetKeyDown(VK_LMENU))
	{
		GameLevel* gameLevel = owner->As<GameLevel>();
		if (gameLevel)
		{
			Monkey* monkey = gameLevel->GetTowerInPosition(position);
			if (monkey)
			{
				// 타워 판매 가격.
				int price = monkey->Sell();

				char message[50] = {};
				sprintf_s(message, 50, "타워가 판매되었습니다. 가격은 %d 입니다.\n", price);
				OutputDebugStringA(message);
			}
			else
			{
				OutputDebugStringA("이 위치에 타워가 없어 판매가 불가능합니다.\n");
			}
		}

		//sellTower();
	}
}

// 타워 설치
void Player::buildTower()
{
	owner->AddActor(new Monkey(monkeyType[Utils::Random(0, 7)], position));
}

// 타워 업글
void Player::upgradeTower()
{
	
}

// 타워 판매
void Player::sellTower()
{
	//owner->DestroyActor();
}