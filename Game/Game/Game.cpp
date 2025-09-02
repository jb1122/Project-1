#include "Game.h"
#include "Level/GameLevel.h"
#include "Level/HomeLevel.h"
#include "Level/MenuLevel.h"

Game* Game::instance = nullptr;

Game::Game()
{
	instance = this;
	
	// 홈 레벨 생성 및 추가
	homeLevel = new HomeLevel();
	AddLevel(homeLevel);
}

Game::~Game()
{
	// 중복 해제 명령됨. -> 주석처리
	//CleanUp();
}

void Game::CleanUp()
{
	// 
	if (showMenu)
	{
		// 홈 레벨 제거
		SafeDelete(backLevel1);
		mainLevel = nullptr;
	}

	// 메뉴 레벨 제거
	SafeDelete(menuLevel);
	Engine::CleanUp();
}

// Home에서 Game으로
void Game::GameStart()
{
	// 게임 레벨, 메뉴 레벨 생성
	gameLevel = new GameLevel();
	menuLevel = new MenuLevel();
	ChangeLevel(gameLevel);

	// 게임 시작하면 메뉴를 보여주는 상태가 아니기 때문에 초기화.
	showMenu = false;
}

// Menu에서 Home으로
void Game::GoToHome()
{
	// 게임 레벨 뒤로 보내고 삭제 + 홈 레벨 새로 불러옴
	//mainLevel = backLevel1;
	//SafeDelete(backLevel2);
	//mainLevel = nullptr;
	backLevel2 = gameLevel;
	SafeDelete(backLevel2);
	ChangeLevel(new HomeLevel());

}

// Menu에서 콘솔 종료
void Game::GameEnd()
{
	backLevel2 = gameLevel;
	SafeDelete(backLevel2);
	Game::Get().Quit();
}

// Game에서 Menu로
void Game::ToggleMenu()
{
	// 화면정리
	system("cls"); // clear screen 명령어 실행

	// 토글 처리
	showMenu = !showMenu;

	if (showMenu)
	{
		// 메인이었던 게임 레벨을 뒤로 밀기
		backLevel2 = gameLevel;

		// 메뉴 레벨을 메인으로 가져와
		mainLevel = menuLevel;
	}
	else
	{
		// 게임레벨을 메인 레벨로 지정
		mainLevel = backLevel2;
	}
}


// 싱글톤
Game& Game::Get()
{
	return *instance;
}