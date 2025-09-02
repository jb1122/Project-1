#pragma once

#include "Engine.h"

class Level;
class Game : public Engine
{
public:
	Game();
	~Game();

	void GameStart();
	void ToggleMenu();
	void GoToHome();
	void GameEnd();

	virtual void CleanUp() override;
	
	static Game& Get();

private:
	Level* homeLevel = nullptr;
	Level* menuLevel = nullptr;
	Level* gameLevel = nullptr;

	// 메뉴에 가려져서 현재 보이지 않는 레벨
	Level* backLevel1 = nullptr; // homeLevel 자리
	Level* backLevel2 = nullptr; // gameLevel 자리

	// 현재 메뉴가 실행되고 있는지
	bool showMenu = false;

	static Game* instance;

};