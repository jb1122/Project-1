#include "Dart.h"
#include <cmath>

Dart::Dart(const Vector2& position, const Vector2& direction)
	: Actor("'", Color::White, position), direction(direction)
{
	SetSortingOrder(10);

	xPosition = (float)position.x;
	yPosition = (float)position.y;
}

void Dart::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	// 이동처리
	Vector2 currentPosition = Position();

	//int moveAmount = static_cast<int>(dartSpeed * deltaTime);

	//xPosition += (float)direction.x * dartSpeed * deltaTime;
	//yPosition += (float)direction.y * dartSpeed * deltaTime;
	//currentPosition.x = (int)xPosition;
	//currentPosition.y = (int)yPosition;

	// xPosition과 yPosition 값은 수정이 안되게 변경
	currentPosition.x = (int)(xPosition + (float)direction.x * dartSpeed * deltaTime);
	currentPosition.y = (int)(yPosition + (float)direction.y * dartSpeed * deltaTime);

	//Vector2 newPosition = currentPosition + direction * dartSpeed * deltaTime;
	//SetPosition(newPosition);
	SetPosition(currentPosition);

	// 일정범위 벗어나면 탄약 제거
	if ( (abs(currentPosition.x - xPosition) > 5) || (abs(currentPosition.y - yPosition) > 5) )
	{
		Destroy();
		return;
	}
}
