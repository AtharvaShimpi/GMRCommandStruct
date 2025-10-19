#pragma once
enum Command
{
		MOVE_BY_DEGREES = 0x00,
		//MOVE_BY_DEGREES_RECOVERY = 0x80,
		MOVE_ARM_BY_DEGREES = 0x01,
		//MOVE_ARM_BY_DEGREES_RECOVERY = 0x81,
		MOVE_BY_MOTION_PROFILE = 0x02,
		//MOVE_BY_MOTION_PROFILE_RECOVERY = 0x82,
		TURN_BY_MOTION_PROFILE = 0x03,
		//TURN_BY_MOTION_PROFILE_RECOVERY = 0x83,
		LINE_FOLLOWER_FOR_DEGREES = 0x04,
		//LINE_FOLLOWER_FOR_DEGREES_RECOVERY = 0x84,
		IDLE_FOR_TIME = 0x05,
		//IDLE_FOR_TIME_RECOVERY = 0x85,
		CHECK_HOOP_COLOR = 0x06,
		//CHECK_HOOP_COLOR_RECOVERY = 0x86,
		END_MOVEMENT = 0x07,
};

struct BaseCommand
{
	Command commandType;
	bool isConfigured;

	byte size[34];		//STAN: The BaseCommand struct size MUST be a multiple of 4 in RobotC!
};
