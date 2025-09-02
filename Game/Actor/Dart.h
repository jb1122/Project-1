#pragma once

#include "Actor/Actor.h"

/*
* 원숭이가 발사하는 탄약
* - 속력, 방향
* - 감지를 여기서?
*/

class Dart : public Actor
{
	RTTI_DECLARATIONS(Dart, Actor)

public:
	Dart(const Vector2& position, const Vector2& direction);

	virtual void Tick(float deltaTime) override;

private:

	Vector2 direction;

	// 속력
	float dartSpeed = 50.0;
 
	float xPosition = 0.0f;
	float yPosition = 0.0f;
};