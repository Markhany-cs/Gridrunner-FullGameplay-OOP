#ifndef UI_INFO_H
#define UI_INFO_H
#include "CMUgraphics.h"
// User Interface information file for GridRunners Mainframe.
// Contains layout parameters, grid dimensions, colors, and mode items.

#define NumHorizontalCells 11
#define NumVerticalCells 9
#define MaxPlayerCount 4

enum GUI_MODE		// Graphical user interface mode
{
	MODE_DESIGN,	// Design mode (startup mode)
	MODE_PLAY       // Play mode
};

//DONE BY MARK
enum DESIGN_MODE_ITEMS // Items of Design Mode
{

	ITM_EXIT,              // Exit Application
	ITM_SWITCH_TO_PLAY_MODE,
	ITM_ADD_ELEVATOR,
	ITM_ADD_CARD,
	ITM_COPY_CARD,
	ITM_CUT_CARD,
	ITM_PASTE_CARD,
	ITM_DELETE_CARD,
	ITM_SAVE_GRID,
	ITM_LOAD_GRID,
	ITM_CANCEL_ACTION,
	ITM_Edit_Card,
	DESIGN_ITM_COUNT	// Number of items in Design Mode
};

//DONE BY MARK
enum PLAY_MODE_ITEMS // Items of Play Mode
{
	ITM_EXIT_playmode,
	ITM_SWITCH_TO_DESIGN_MODE,
	ITM_ROLL_DICE,		// Roll Execution Dice
	ITM_New_game,
	ITM_Input_Dice_value,
	PLAY_ITM_COUNT		// Number of items in Play Mode
};
//Added by mark
enum Cards
{
	card0,
	card1,
	card2,
	card3,
	card4,
	card5,
	card6,
	card7,
	card8,
	card9,
	card10,
	card11,
	card12,
	card13,
	noofcards,
};

__declspec(selectany) // Prevent redefinition error

struct UI_Info	// User Interface Info       
{
	GUI_MODE InterfaceMode;

	int	width, height,			// Window width and height
		wx, wy,				// Window starting coordinates
		StatusBarHeight,		// Status Bar Height
		ToolBarHeight,			// Tool Bar Height
		MenuItemWidth;			// Width of each item in toolbar menu

	int CellHeight;				// Height of 1 CELL
	int CellWidth;				// Width of 1 CELL

	color MsgColor;				// Messages color (statusbar)
	color PlayerInfoColor;		// Players' Info color (toolbar right)

	color CellColor_HasCard;	// Cell color if it has a program card
	color CellColor_NoCard;		// Cell color if empty

	color ToolBarColor;			// Toolbar background color
	color StatusBarColor;		// Statusbar background color

	color GridLineColor;		// Color of mainframe grid lines

	int CellNumFont;			// Font size of cell numbers
	color CellNumColor;			// Cell number color

	int CardNumFont;			// Font size of program card numbers
	color CardNumColor;			// Program card number color

	int ElevatorXOffset;		// Horizontal space offset for elevator
	int ElevatorYOffset;		// Vertical space offset for elevator


	color PlayerColors[MaxPlayerCount];	//  colors for GridRunners 1 to 4

} UI;

#endif