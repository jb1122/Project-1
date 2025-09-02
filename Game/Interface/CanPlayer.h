#pragma once

#include "Math/Vector2.h"

class CanPlayer
{
public:
	// 플레이어가 타워를 설치할 수 있는지
	virtual bool CanCreateTowerInPlace( // 순수가상함수
		const Vector2& playerPosition
	) = 0;
};