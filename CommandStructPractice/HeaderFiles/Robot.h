#pragma once
#include "BaseCommand.h"
#define NUMBER_OF_COMMANDS 6
/*
enum RecoveryStates
{
		NotRecoveryState,
		RecoveryState
};
*/
struct Robot
{
	int currentCommandIndex;	//STAN: Array index MUST be INT!
//	RecoveryStates states;
	BaseCommand commands[NUMBER_OF_COMMANDS];
};
Robot* robot;
