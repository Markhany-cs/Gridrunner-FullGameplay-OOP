#ifndef DEFS_H
#define DEFS_H
#include "CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode	
	ADD_ELEVATOR,
	ADD_CARD,
	EXIT,
	TO_PLAY_MODE,
	DELETE_CARD,
	SAVE_GRID,
	LOAD_GRID,
	CANCEL_ACTION,
	Edit_Card,

	// [2] Actions of Play Mode
	EXIT_playmode,
	TO_DESIGN_MODE,
	ROLL_DICE,
	New_game,
	Input_Dice_value,
	Poison,

	// [3] Navigation / Click Areas
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};
enum ObjectType
{
	Elevator_Type,
    Card_Type
};

#endif