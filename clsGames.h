#pragma once
#include <iostream>
#include <cmath>
#include <ctime>
#include <string>

using namespace std;

class clsGames
{
protected:


	enum enGameChoice { Stone = 1, Peper = 2, Scissor = 3 };
	enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

	struct stRoundInfo
	{
		short RoundNumber = 0;
		enGameChoice Player1Choice;
		enGameChoice ComputerChoice;
		enWinner Winner;
		string WinnerName;
	};
	struct stGameResult
	{
		short GameRounds = 0;
		short Player1WinTime = 0;
		short Computer2WinTime = 0;
		short DrawTime = 0;
		enWinner GameWinner;
		string WinnerName = "";

	};

 static	int RandomNumber(int From, int To)
	{
		int randNum = rand() % (To - From + 1) + From;
		return randNum;


	}


 static	string WinnerName(enWinner Winner)
	{

		string arrWinnerName[3] = { "Player1 ","Computer","NoWinner" };

		return arrWinnerName[Winner - 1];



	}
 static	enWinner WhoTheRound(stRoundInfo RoundInfo)
	{
		if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
		{
			return enWinner::Draw;

		}
		switch (RoundInfo.Player1Choice)
		{
		case enGameChoice::Stone:
			if (RoundInfo.ComputerChoice == enGameChoice::Peper)
			{
				return enWinner::Computer;
			}
			break;
		case enGameChoice::Peper:
			if (RoundInfo.ComputerChoice == enGameChoice::Scissor)
			{
				return enWinner::Computer;
			}
			break;
		case enGameChoice::Scissor:
			if (RoundInfo.ComputerChoice == enGameChoice::Stone)
			{
				return enWinner::Computer;
			}
			break;

		}
		return enWinner::Player1;
	}

 static	string ChoiceName(enGameChoice Choice)
	{
		string arrChoiceName[3] = { "Stone","Peper","Scissor" };
		return arrChoiceName[Choice - 1];

	}

  static	void SetWinScreenColor(enWinner Winner)
	{
		switch (Winner)
		{
		case enWinner::Player1:
			system("color 2F");
			break;
		case enWinner::Computer:
			system("color 4F");
			cout << "\a";
			break;
		default:
			system("color 6F");
			break;


		}
	}

static	void PrintRoundResult(stRoundInfo RoundInfo)
	{
		cout << "\n__________________Round [" << RoundInfo.RoundNumber << "]________________\n\n";
		cout << "Player1 Choice:" << ChoiceName(RoundInfo.Player1Choice) << endl;
		cout << "Computer Choice:" << ChoiceName(RoundInfo.ComputerChoice) << endl;
		cout << "Round Winner: [" << RoundInfo.WinnerName << "] \n";
		cout << "______________________________________________\n" << endl;
		SetWinScreenColor(RoundInfo.Winner);

	}
 static	enWinner WhoWinnerTheGame(short Player1WinTime, short ComputerWinTime)
	{
		if (Player1WinTime > ComputerWinTime)
		{
			return enWinner::Player1;
		}
		else if (ComputerWinTime > Player1WinTime)
		{
			return enWinner::Computer;
		}
		else
		{
			return enWinner::Draw;
		}

	}
 static	stGameResult FillGameResults(int GameRounds, short Player1WinTime, short ComputerWinTime, short DrawTime)
	{
		stGameResult GameResult;

		GameResult.GameRounds = GameRounds;
		GameResult.Player1WinTime = Player1WinTime;
		GameResult.Computer2WinTime = ComputerWinTime;
		GameResult.DrawTime = DrawTime;
		GameResult.GameWinner = WhoWinnerTheGame(Player1WinTime, ComputerWinTime);
		GameResult.WinnerName = WinnerName(GameResult.GameWinner);
		return GameResult;
	}
static	enGameChoice ReadPlayer1Choice()
	{
		short Choice = 1;
		do
		{
			cout << "\n Your Choice: [1]:Stone, [2]:Peper, [3]:Scissors ?";
			cin >> Choice;

		} while (Choice < 1 || Choice >3);

		return (enGameChoice)Choice;
	}
static	enGameChoice GetComputerChoice()
	{
		return (enGameChoice)RandomNumber(1, 3);
	}



 static	stGameResult PlayGame(short HowManyRounds)
	{
		stRoundInfo RoundInfo;
		short PlayerTime = 0, ComputerTime = 0, DrawTime = 0;
		for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
		{
			cout << "\n Round [" << GameRound << "] Begins:\n";
			RoundInfo.RoundNumber = GameRound;
			RoundInfo.Player1Choice = ReadPlayer1Choice();
			RoundInfo.ComputerChoice = GetComputerChoice();
			RoundInfo.Winner = WhoTheRound(RoundInfo);
			RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);
			if (RoundInfo.Winner == enWinner::Player1)
				PlayerTime++;
			else if (RoundInfo.Winner == enWinner::Computer)
				ComputerTime++;
			else
				DrawTime++;

			PrintRoundResult(RoundInfo);
		}
		return FillGameResults(HowManyRounds, PlayerTime, ComputerTime, DrawTime);
	}




	static	string Tabs(short NumberOfTabs)
	{
		string t = "";
		for (int i = 1; i < NumberOfTabs; i++)
		{
			t = t + "\t";
			cout << t;
		}
		return t;

	}

  static	void ShowFinalGameResults(stGameResult GameResults)
	{
		cout << Tabs(2) << " ---------------------------(Game Results)-------------------------------\n\n";
		cout << Tabs(2) << " Game Rounds          : " << GameResults.GameRounds << endl;
		cout << Tabs(2) << " Player1 win Times    : " << GameResults.Player1WinTime << endl;
		cout << Tabs(2) << " Computer win Times   : " << GameResults.Computer2WinTime << endl;
		cout << Tabs(2) << " Draw Times           : " << GameResults.DrawTime << endl;
		cout << Tabs(2) << " Final Winner         : " << GameResults.WinnerName << endl;
		cout << Tabs(2) << "--------------------------------------------------------------------------\n\n";


	}

	static void ShowGameOverScreen()
	{
		cout << Tabs(2) << "------------------------------------------------------------------------\n\n";
		cout << Tabs(2) << "                           +++ Game Over +++\n";
		cout << Tabs(2) << "------------------------------------------------------------------------\n\n";

	}

  static	short ReadHowManyRounds()
	{
		short GameRounds = 1;
		do
		{
			cout << " How Many Rounds 1 to 10? \n";
			cin >> GameRounds;

		} while (GameRounds < 1 || GameRounds > 10);
		return GameRounds;
	}



};

