#include "Level/Level.h"
#include "GameLevel.h"
#include "Game/Game.h"
#include "Core/Input.h"

#include "Actor/Balloon.h"
#include "Actor/Monkey.h"
#include "Actor/Dart.h"
#include "Actor/Base.h"
#include "Actor/Player.h"
#include "Actor/Wall.h"
#include "Actor/Road.h"
#include "Actor/Ground.h"

#include "Utils/Utils.h"
#include "Math/Vector2.h"
#include <iostream>

// 타입 종류
static const char directionRoad[] =
{
	'>',
	'<',
	'v',
	'^'
};

GameLevel::GameLevel()
{
	// 맵파일 읽도록 명령
	ReadMapFile("Map.txt");

	// @Test 임시로 테스트 액처 추가함.
	//AddActor(new Player());

	//@Test
	enemySpawnTimer.SetTargetTime(Utils::RandomFloat(1.0f, 2.0f));

}

GameLevel::~GameLevel()
{
}

void GameLevel::BeginPlay()
{
	super::BeginPlay();
}

// 입력처리
void GameLevel::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	// balloon 스폰
	SpawnBalloon(deltaTime);

	// 작성자: 안재범.
	// monkey가 balloon을 감지하는 처리.
	DetectBalloons();

	// balloon가 dart로 맞았을 때
	ProcessCollisionDartAndBallons();

}

void GameLevel::Render()
{
	super::Render();
}

// 이 자리에 타워 설치할 수 있나 여부 반환
bool GameLevel::CanCreateTowerInPlace(const Vector2& playerPosition)
{
	// Ground,Monkey 좌표 가져오기
	std::vector<Ground*> groundActors;
	std::vector<Monkey*> monkeyActors;
	for (Actor* const actor : actors)
	{
		Ground* ground = actor->As<Ground>();
		if (ground)
		{
			groundActors.emplace_back(ground);
		}
	}
	for (Actor* const actor : actors)
	{
		Monkey* monkey = actor->As<Monkey>();
		if (monkey)
		{
			monkeyActors.emplace_back(monkey);
		}
	}

	// Ground와 Player 위치 비교 후 명령 
	for (Ground* const groundActor : groundActors)
	{
		if (groundActor->Position() == playerPosition)
		{
			return true;
		}
	}
	// Monkey와 Player 위치 비교 후 명령
	for (Monkey* const monkeyActor : monkeyActors)
	{
		if (monkeyActor->Position() == playerPosition)
		{
			return false;
		}
	}

	return false;
}

// 플레이어 위치에 있는 타워 반환 -> 업글 함수에 씀.
Monkey* GameLevel::GetTowerInPosition(const Vector2& playerPosition)
{
	for (Actor* const actor : actors)
	{
		// 플레이어와 같은 위치에 있는 액터가 타워이면 true 반환.
		if (actor->Position() == playerPosition && actor->As<Monkey>())
		{
			return actor->As<Monkey>();
		}
	}

	return nullptr;
}

// 좌표에 있는 방향 타일의 문자열 반환 (>, <, ^, v)
//const char* GameLevel::GetTileAt(float xPosition, float yPosition)
const char* GameLevel::GetTileAt(int xPosition, int yPosition)
{
	// 모든 액터에서 함수에 전달된 위치에 있는 액터 검색.
	for (Actor* const actor : actors)
	{
		Road* road = actor->As<Road>();
		if (road)
		{
			if (road->Position() == Vector2(xPosition, yPosition))
			{
				return road->GetImage();
			}
		}

		Base* base = actor->As<Base>();
		if (base)
		{
			if (base->Position() == Vector2(xPosition, yPosition))
			{
				return base->GetImage();
			}
		}
	}

	return nullptr;
}

// 게임 클리어 됐는지 반환
bool GameLevel::CheckGameClear()
{
	return false;
}

// 맵파일 읽는 함수
void GameLevel::ReadMapFile(const char* filename)
{
	// Assets 경로
	char filepath[256] = { };
	sprintf_s(filepath, 256, "../Assets/%s", filename);
	FILE* file = nullptr;
	fopen_s(&file, filepath, "rt");
	if (file == nullptr) // 예외처리
	{
		std::cout << "맵 파일 읽기 실패: " << filename << "\n";
		__debugbreak();
		return;
	}

	// 파일 크기 결정
	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);
	// buffer 크기 결정
	char* buffer = new char[fileSize + 1];
	memset(buffer, 0, fileSize + 1);
	size_t readSize = fread(buffer, sizeof(char), fileSize, file);

	// 파싱
	int index = 0;
	int size = (int)readSize;
	Vector2 position;
	while (index < size)
	{
		char mapCharacter = buffer[index++]; // 맵 문자 확인.
		if (mapCharacter == '\n') // 개행 문자 처리 - 문자열 맨 마지막은 항상 개행 문자.
		{
			// 다음 줄로 넘기면서 x좌표 초기화.
			++position.y;
			position.x = 0;
			continue;
		}
		switch (mapCharacter) // 각 문자별로 처리
		{
		case '#':	// Wall
			AddActor(new Wall(position));
			break;
		case '.':	//Ground
			AddActor(new Ground(position));
			break;
		case 'p':	// Player
			AddActor(new Player(position));
			break;
		case '>':	// Direction
			AddActor(new Road(">", position));
			break;
		case '<':	// Direction
			AddActor(new Road("<", position));
			break;
		case '^':	// Direction
			AddActor(new Road("^", position));
			break;
		case 'v':	// Direction
			AddActor(new Road("v", position));
			break;
		case 'B':	// End 지점 -> Base
			AddActor(new Base(position));
			break;
		}
		++position.x;
	}
	delete[] buffer;
	fclose(file);
}

// balloon 스폰
void GameLevel::SpawnBalloon(float deltaTime)
{
	enemySpawnTimer.Tick(deltaTime);

	// 타임 아웃 확인
	if (!enemySpawnTimer.IsTimeout())
	{
		return;
	}

	// 타이머 정리
	enemySpawnTimer.Reset();
	enemySpawnTimer.SetTargetTime(Utils::RandomFloat(1.0f, 2.0f));
	//enemySpawnTimer.SetTargetTime(300.0f);

	// 적 생성 로직
	// 배열 길이 구하기
	static int length = sizeof(balloonType) / sizeof(balloonType[0]);
	// 배열 인덱스 랜덤으로 구하기
	int index = Utils::Random(0, length - 1);
	// 적 액터 생성
	AddActor(new Balloon(balloonType[index], Vector2(40,0)));
}

void GameLevel::DetectBalloons()
{
	// 풍선 검색.
	std::vector<Balloon*> balloons;
	for (Actor* const actor : actors)
	{
		Balloon* balloon = actor->As<Balloon>();
		if (balloon)
		{
			balloons.emplace_back(balloon);
			continue;
		}
	}

	// 타워에게 감지 요청.
	for (Actor* const actor : actors)
	{
		Monkey* monkey = actor->As<Monkey>();
		if (monkey)
		{
			monkey->Detect(balloons);
			continue;
		}
	}
}

// balloon 움직임
//void GameLevel::BalloonMove()
//{
//	std::vector<Balloon*> balloons;
//	std::vector<Road*> roads;
//
//	// 두 타입의 액터를 검색해서 배열 채우기
//	for (Actor* const actor : actors)
//	{
//		Balloon* balloon = actor->As<Balloon>();
//		if (balloon)
//		{
//			balloons.emplace_back(balloon);
//			continue;
//		}
//		Road* road = actor->As<Road>();
//		if (road)
//		{
//			roads.emplace_back(road);
//		}
//	}
//
//	
//	for (auto* balloon : balloons)
//	{
//		for (auto* road : roads)
//		{
//			// 두 액터가 서로 겹쳤는지 확인
//			if (balloon->TestIntersect(road))
//			{
//				const char* dirImage = road->GetImage();
//				if (!dirImage) continue;
//
//				switch (dirImage[0])
//				{
//				case '>':
//					balloon->SetPosition(balloon->GetPosition() + Vector2(1, 0));
//					break;
//				case '<':
//					balloon->SetPosition(balloon->GetPosition() + Vector2(-1, 0));
//					break;
//				case '^':
//					balloon->SetPosition(balloon->GetPosition() + Vector2(0, -1));
//					break;
//				case 'v':
//					balloon->SetPosition(balloon->GetPosition() + Vector2(0, 1));
//					break;
//				}
//
//				continue;
//			}
//		}
//	}
//}

// dart와 balloon 충돌
void GameLevel::ProcessCollisionDartAndBallons()
{
	std::vector<Dart*> darts;
	std::vector<Balloon*> balloons;

	// 두 타입의 액터를 검색해서 배열 채우기
	for (Actor* const actor : actors)
	{
		Dart* dart = actor->As<Dart>();
		if (dart)
		{
			darts.emplace_back(dart);
			continue;
		}
		Balloon* balloon = actor->As<Balloon>();
		if (balloon)
		{
			balloons.emplace_back(balloon);
		}

		for (auto* dart : darts)
	{
		for (auto* balloon : balloons)
		{
			// 두 액터가 서로 겹쳤는지 확인
			if (dart->TestIntersect(balloon))
			{
				balloon->Destroy();
				dart->Destroy();
				
				// TODO 레이어 하나씩 제거되는거로
				//if (balloon->layer)
				//{
				//
				//}



				// TODO 돈 증가
				

				continue;
			}
		}
	}
	}

	// 예외처리 (안해도 상황 확인)
	if (darts.size() == 0 || balloons.size() == 0)
	{
		return;
	}

	// 충돌처리
	for (auto* dart : darts)
	{
		for (auto* balloon : balloons)
		{
			// 두 액터가 서로 겹쳤는지 확인
			if (dart->TestIntersect(balloon))
			{
				balloon->Destroy();
				dart->Destroy();

				// TODO 돈 증가
				

				continue;
			}
		}
	}
}

// balloon이 마지막 지점 도달
//void GameLevel::EndPop()
//{
	//// Base에 닿으면 Balloon 제거
	//std::vector<Base*> bases;
	//std::vector<Balloon*> balloons;
	//// 두 타입의 액터를 검색해서 배열 채우기
	//for (Actor* const actor : actors)
	//{
	//	Base* base = actor->As<Base>();
	//	if (base)
	//	{
	//		bases.emplace_back(base);
	//		continue;
	//	}
	//}
	//for (Actor* const actor : actors)
	//{
	//	Balloon* balloon = actor->As<Balloon>();
	//	if (balloon)
	//	{
	//		balloons.emplace_back(balloon);
	//	}
	//}
	//// 예외처리 (안해도 상황 확인)
	////if (bases.size() == 0 || balloons.size() == 0)
	////{
	////	return;
	////}
	//
	//// balloon와 base 충돌처리
	//for (auto* base : bases)
	//{
	//	for (auto* balloon : balloons)
	//	{
	//		// 두 액터가 서로 겹쳤는지 확인
	//		if (balloon->TestIntersect(base))
	//		{
	//			balloon->Destroy();
	//
	//			// hp 깎임
	//			if (hp > 1)
	//			{
	//				hp -= 1;
	//				if (hp == 0)
	//					isBaseRuined = true;
	//			}
	//
	//			continue;
	//		}
	//	}
	//}

	// base 좌표 구하기 -> Balloon에서의 tile 판단으로 넘김
	//base->Position
	// balloon이 거길 도달했나 확인
	//std::vector<Balloon*> balloons;
	//for (Actor* const actor : actors)
	//{
	//	Balloon* balloon = actor->As<Balloon>();
	//	if (balloon)
	//	{
	//		balloons.emplace_back(balloon);
	//	}
	//
	//	Vector2 balloonPosition = (balloon->Position());
	//	
	//	if (balloonPosition == Vector2(1, 21))
	//	{
	//		balloon->Destroy();
	//
	//		if (hp > 1)
	//		{
	//			hp -= 1;
	//		}
	//		else if (hp == 0)
	//		{
	//			hp = 0;
	//			Game::Get().GameEnd();
	//		}
	//	}
	//}


	// 도달했으면 balloon 해제
	// 

//}