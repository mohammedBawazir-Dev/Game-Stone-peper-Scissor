#pragma once
#include <iostream>
#include <cmath>
#include <string>
#include "clsGames.h"
using namespace std;

class clsStartGame : protected clsGames
{

private:
	
  static void _ResetScreen()
	{
	  system("cls");
		system("color 0F");
   }


public:

   static	void StartGame()
	{
		char PlayAgin = 'Y';

		do
		{
			_ResetScreen();
			stGameResult GameResult = PlayGame(ReadHowManyRounds());
			ShowGameOverScreen();
			ShowFinalGameResults(GameResult);
			cout << endl <<Tabs(4)  << "Do you want to Play agin ? y/n";
			cin >> PlayAgin;

		} while (PlayAgin == 'Y' || PlayAgin == 'y');
	}

};

