#pragma once
#include "Robot.h"

struct IdleForTime
{
	Command commandType;
	bool isConfigured;
	unsigned short duration;

};

void initIdleForTime(unsigned short duration)
{
	VERIFY(sizeof(IdleForTime) <= sizeof(BaseCommand));

	IdleForTime* data = (IdleForTime*)robot->commands[robot->currentCommandIndex];

	data->commandType = IDLE_FOR_TIME;
	data->isConfigured = false;

	data->duration = duration;

	robot->currentCommandIndex++;
}

void configureIdleForTime(IdleForTime* data)
{

	if(data->isConfigured)
	{
		return;
	}

	writeDebugStreamLine("currentCommandIndex: %i", robot->currentCommandIndex);
	time1[T1] = 0;

	data->isConfigured = true;
}

void finalizeIdleForTime(IdleForTime* data)
{
	data->isConfigured = false;
	motor[leftMotor] = 0;
	motor[rightMotor] = 0;
}

bool hasWaited(IdleForTime* data)
{
	if((unsigned short)time1[T1] > data->duration)
	{
		return true;
	}
	return false;
}
