#pragma once
#include "BaseCommand.h"
#define NUMBER_OF_COMMANDS 20

enum RecoveryStates
{
		NotRecoveryState,
		RecoveryState
};

struct Robot
{
	int currentCommandIndex;	//STAN: Array index MUST be INT!
	RecoveryStates states;
	bool isRed;
	bool isNoColor;
	byte lastFailedCommandIndex;
	BaseCommand commands[NUMBER_OF_COMMANDS];
};
Robot robot;
