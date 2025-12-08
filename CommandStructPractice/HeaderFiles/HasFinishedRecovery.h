#pragma once
#include "Headers.h"

struct HasCompletedRecovery
{
	Command commandType;
	bool isConfigured;
}
void initHasCompletedRecovery()
{
		VERIFY(sizeof(hasCompletedRecovery) <= sizeof(BaseCommand));
		HasCompletedRecovery hasCompletedRecovery;
		hasCompletedRecovery.commandType = HAS_COMPLETED_RECOVERY;
		hasCompletedRecovery.isConfigured = false;
		BaseCommand* storageLocation = &(robot.commands[robot.currentCommandIndex]);
		memcpy(storageLocation,hasCompletedRecovery,sizeof(hasCompletedRecovery));
}
