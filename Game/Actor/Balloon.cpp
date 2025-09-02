#include "Balloon.h"
#include "Actor/Road.h"
#include "Utils/Utils.h"
#include "Math/Vector2.h"
#include "Level/GameLevel.h"

Balloon::Balloon(const char* image, const Vector2& position)
	: Actor(image, Color::Red, position)//, layer(layer)
{
	// 몇 겹 풍선인지
	//layer = Utils::Random(1, 2);
	//switch (layer)
	//{
	//case 1:
	//	this->color = Color::Yellow;
	//	break;
	//case 2:
	//	this->color = Color::Red;
	//	break;
	//}

	SetSortingOrder(6);

	xPosition = (float)position.x;
	yPosition = (float)position.y;

	// 시작 위치
	

	// TODO 몇 겹인지에 따라 풍선 구별

}

Balloon::~Balloon()
{
}

// 입력처리
void Balloon::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	GameLevel* gameLevel = owner->As<GameLevel>();

	// ??? 이 코드의 목적.
	const char* tile = gameLevel->GetTileAt(Position().x, Position().y);
	
	// tile에 nullptr이 넘어올 수 있음.
	if (tile == nullptr)
	{
		// 다음에 이동할 위치가 Road가 아니기 때문에 이동 처리 안함.
		return;
	}
	
	// 방향 설정
	switch (tile[0])
	{
	case '>': direction = MoveDirection::RIGHT; break;
	case '<': direction = MoveDirection::LEFT;  break;
	case '^': direction = MoveDirection::UP;    break;
	case 'v': direction = MoveDirection::DOWN;  break;
	case 'B': Destroy();
	}
	
	// 이동
	switch (direction)
	{
	case MoveDirection::RIGHT: 
		xPosition = xPosition + moveSpeed * (+1.0f) * deltaTime;
		yPosition = yPosition;
		break;
	case MoveDirection::LEFT:  
		xPosition = xPosition + moveSpeed * (-1.0f) * deltaTime;
		yPosition = yPosition;		
		break;
	case MoveDirection::UP:    
		xPosition = xPosition;
		yPosition = yPosition + moveSpeed * (-1.0f) * deltaTime;
		break;
	case MoveDirection::DOWN:  
		xPosition = xPosition;
		yPosition = yPosition + moveSpeed * (+1.0f) * deltaTime;
		break;
	}

	// 작성자: 안재범.
	SetPosition(Vector2((int)xPosition, (int)yPosition));

	// 테스트.
	//char debugMessage[100] = {};
	//sprintf_s(debugMessage, 100, "xPosition: %f, yPosition: %f\n", xPosition, yPosition);
	//OutputDebugStringA(debugMessage);
}

//Vector2 Balloon::GetPosition() const
//{
//	return Vector2((int)xPosition, (int)yPosition);
//}

void Balloon::SetPosition(const Vector2& pos)
{
	Actor::SetPosition(pos);

	// 작성자: 안재범. 이 코드 문제 있음.
	//xPosition = (float)pos.x;
	//yPosition = (float)pos.y;
}