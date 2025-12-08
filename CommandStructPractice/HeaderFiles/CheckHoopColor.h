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

	CheckHoopColor checkHC;
	checkHC.commandType = CHECK_HOOP_COLOR;
	if(isRecovery)
	{
		checkHC.commandType = CHECK_HOOP_COLOR_RECOVERY;
	}
	checkHC.isConfigured = false;
	checkHC.colorCheck = colorCheck;

	BaseCommand* storageLocation = robot.commands[robot.currentCommandIndex];
	memcpy(storageLocation,checkHC,sizeof(checkHC));

	robot.currentCommandIndex++;

}

void configureCheckHoopColor(CheckHoopColor* data)
{
	if(data->isConfigured)
	{
		return;
	}
		writeDebugStreamLine("currentCommandIndex: %i", robot.currentCommandIndex);

	nMotorEncoder[armMotor] = 0;

	data->isConfigured = true;
}

void finalizeCheckHoopColor(CheckHoopColor* data)
{
	data->isConfigured = false;
	motor[armMotor] = 0;
}

bool isHoopColorCorrectWithInput(TColors colorCheck)
{
	if(SensorValue[Color] == colorCheck)
	{
		return true;
	}
	return false;
}

bool isHoopColorCorrect(CheckHoopColor* data)
{
	if(SensorValue[Color] == data->colorCheck)
	{
		return true;
	}
	return false;
}
