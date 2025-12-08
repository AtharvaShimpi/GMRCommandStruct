#pragma once
struct End
{
	Command commandType;
	bool isConfigured;
	short fill;
};

void initEnd()
{
	VERIFY(sizeof(End) <= sizeof(BaseCommand));

	End end;
	end.commandType = END_MOVEMENT;
	end.isConfigured = false;

	BaseCommand* storageLocation = &(robot.commands[robot.currentCommandIndex]);
	memcpy(storageLocation, end, sizeof(End));
}
