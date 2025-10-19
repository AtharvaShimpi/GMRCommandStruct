#pragma once
#include "Robot.h"

struct CheckHoopColor
{
	Command commandType;
	bool isConfigured;
	TColors colorCheck;
}

void initCheckHoopColor(TColors colorCheck,bool isRecovery = false)
{
	VERIFY(sizeof(CheckHoopColor) <= sizeof(BaseCommand));

	CheckHoopColor* data = (CheckHoopColor*) &robot->commands[robot->currentCommandIndex];
	data->commandType = CHECK_HOOP_COLOR;
	if(isRecovery)
	{
	 	//data->commandType = CHECK_HOOP_COLOR_RECOVERY;
	}
	data->isConfigured = false;

	data->colorCheck = colorCheck;
}

void configureCheckHoopColor(CheckHoopColor* data)
{
	if(data->isConfigured)
	{
		return;
	}
		writeDebugStreamLine("currentCommandIndex: %i", robot->currentCommandIndex);

	nMotorEncoder[armMotor] = 0;

	data->isConfigured = true;
}

void finalizeCheckHoopColor(CheckHoopColor* data)
{
	data->isConfigured = false;
	motor[armMotor] = 0;
}

bool isHoopColorCorrect(CheckHoopColor* data)
{
	if(SensorValue[Color] == data->colorCheck)
	{
		return true;
	}
	if((TColors)SensorValue[Color] != REDCOLOR ||(TColors) SensorValue[Color] != BLUECOLOR)
	{
	//	robot->states = RecoveryState;
	}
	return false;
}
