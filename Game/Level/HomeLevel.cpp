#include <iostream>

#include "HomeLevel.h"
#include "Game/Game.h"
#include "Utils/Utils.h"
#include "Input.h"

HomeLevel::HomeLevel()
{
	// Start Game
	items.emplace_back(new HomeItem(
		"Start Game",
		[]() { Game::Get().GameStart(); }
	));
	
	//Quit Game
	items.emplace_back(new HomeItem(
		"Quit Game",
		[]() { Game::Get().Quit(); }
	));

	// 아이템 수 미리 저장
	length = static_cast<int>(items.size());
}

HomeLevel::~HomeLevel()
{
	for (HomeItem* item : items)
	{
		SafeDelete(item);
	}
	items.clear();
}

void HomeLevel::Tick(float deltaTime)
{
	super::Tick(deltaTime);

	// 입력 처리
	if (Input::Get().GetKeyDown(VK_UP))
	{
		currentIndex = (currentIndex - 1 + length) % length;
	}
	if (Input::Get().GetKeyDown(VK_DOWN))
	{
		currentIndex = (currentIndex + 1) % length;
	}

	// Enter 키 입력.
	if (Input::Get().GetKeyDown(VK_RETURN))
	{
		// 메뉴 아이템이 저장하고 있는 함수 호출.
		items[currentIndex]->onSelected();
	}
}

void HomeLevel::Render()
{
	super::Render();

	// 제목 출력
	Engine::Get().WriteToBuffer(Vector2::Zero, "BLOONS TD", unselectedColor); // 더블버퍼에서는 cout대신 이거로

	// 메뉴 아이템 렌더링.
	for (int ix = 0; ix < length; ++ix)
	{
		// 아이템 색상 확인.
		Color textColor =
			(ix == currentIndex) ? selectedColor : unselectedColor;

		Engine::Get().WriteToBuffer(
			Vector2(0, 2 + ix),
			items[ix]->menuText,
			textColor
		);
	}
}
