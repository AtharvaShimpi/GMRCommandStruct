#pragma once
struct End
{
	Command commandType;
	bool isConfigured;
};

void initEnd()
{
	VERIFY(sizeof(End) <= sizeof(BaseCommand));
	End* data = (End*) robot->commands[robot->currentCommandIndex];
	data->commandType = END_MOVEMENT;
	data->isConfigured = false;
}
