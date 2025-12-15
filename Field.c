#include <stdio.h>
#include <stdlib.h>

#include "Field.h"
#include "BOARD.h"

void FieldPrint_UART(Field *own_field, Field * opp_field)
{
    int row, col;
    
    printf("Own Field:\n");
    
    //print own_field
    //print column numbers and divider
    printf("    0 1 2 3 4 5 6 7 8 9\n   ---------------------\n");
    
    //iterate through rows
    for (row = 0; row < FIELD_ROWS; row++) {
        //print row number
        printf("%d [ ", row);
        
        //iterate through columns
        for (col = 0; col < FIELD_COLS; col++) {
            //print own_field's [row, col] cell
            printf("%d ", own_field->grid[row][col]);
        }
        //move to next line
        printf("]\n");
    }
    
    printf("\nOpponent Field:\n");
    
    //print opp_field
    //print column numbers and divider
    printf("    0 1 2 3 4 5 6 7 8 9\n   ---------------------\n");
    
    //iterate through rows
    for (row = 0; row < FIELD_ROWS; row++) {
        //print row number
        printf("%d [ ", row);
        
        //iterate through columns
        for (col = 0; col < FIELD_COLS; col++) {
            //print opp_field's [row, col] cell
            printf("%d ", opp_field->grid[row][col]);
        }
        //move to next line
        printf("]\n");
    }
}

void FieldInit(Field *own_field, Field * opp_field)
{
    //iterate through rows
    for (int row = 0; row < FIELD_ROWS; row++) {
        //iterate through columns
        for (int col = 0; col < FIELD_COLS; col++) {
            //initialize own_field and opp_filed [row, col]
            own_field->grid[row][col] = FIELD_SQUARE_EMPTY;
            opp_field->grid[row][col] = FIELD_SQUARE_UNKNOWN;
        }
    }
    
    //fill opp_field's boatLives parameters
    opp_field->smallBoatLives = FIELD_BOAT_SIZE_SMALL;
    opp_field->mediumBoatLives = FIELD_BOAT_SIZE_MEDIUM;
    opp_field->largeBoatLives = FIELD_BOAT_SIZE_LARGE;
    opp_field->hugeBoatLives = FIELD_BOAT_SIZE_HUGE;
}

SquareStatus FieldGetSquareStatus(const Field *f, uint8_t row, uint8_t col)
{
    //if given invalid field locations
    if (row > FIELD_ROWS || col > FIELD_COLS || row < 0 || col < 0) {
        return FIELD_SQUARE_INVALID;
    } else {
        //if field locations are valid, return status of referenced square
        return f->grid[row][col];
    }
}

SquareStatus FieldSetSquareStatus(Field *f, uint8_t row, uint8_t col, SquareStatus p)
{
    //store old value of specified field location
    SquareStatus oldFieldLoc = f->grid[row][col];
    
    //set new value at specified field location
    f->grid[row][col] = p;
    
    //return the old value of the field location
    return oldFieldLoc;
}

uint8_t FieldAddBoat(Field *own_field, uint8_t row, uint8_t col, BoatDirection dir, BoatType boat_type)
{
    //if given invalid field locations
    if (row > FIELD_ROWS || col > FIELD_COLS || row < 0 || col < 0) {
        return STANDARD_ERROR;
    }
    
    int x, y;
    int len = 0;
    int fillSize = 0;
    
    //set len and fillSize depending on boat type
    switch (boat_type) {
    case FIELD_BOAT_TYPE_SMALL:
        len = 3;
        fillSize = FIELD_SQUARE_SMALL_BOAT;
        break;
    case FIELD_BOAT_TYPE_MEDIUM:
        len = 4;
        fillSize = FIELD_SQUARE_MEDIUM_BOAT;
        break;
    case FIELD_BOAT_TYPE_LARGE:
        len = 5;
        fillSize = FIELD_SQUARE_LARGE_BOAT;
        break;
    case FIELD_BOAT_TYPE_HUGE:
        len = 6;
        fillSize = FIELD_SQUARE_HUGE_BOAT;
        break;
    }
    
    //check if boat can fit in desired position
    switch (dir) {
    case FIELD_DIR_SOUTH:
        //check if entire boat fits in field
        if ((row + len) > FIELD_ROWS) {
            return STANDARD_ERROR;
        }
        
        //check if all cells boat will occupy are empty
        //iterate through rows starting from specified row
        for (y = row; y < row + len; y++) {
            //if cell is not empty
            if (own_field->grid[y][col] != FIELD_SQUARE_EMPTY) {
                return STANDARD_ERROR;
            }
        }
        break;
    case FIELD_DIR_EAST:
        //check if entire boat fits in field
        if ((col + len) > FIELD_COLS) {
            return STANDARD_ERROR;
        }
        
        //check if all cells boat will occupy are empty
        //iterate through columns starting from specified columns
        for (x = col; x < col + len; x++) {
            //if cell is not empty
            if (own_field->grid[row][x] != FIELD_SQUARE_EMPTY) {
                return STANDARD_ERROR;
            }
        }
        break;
    }
    
    //modify field
    switch (dir) {
    case FIELD_DIR_SOUTH:
        //iterate through rows starting from specified row
        for (y = row; y < row + len; y++) {
            own_field->grid[y][col] = fillSize;
        }
        break;
    case FIELD_DIR_EAST:
        //iterate through columns starting from specified columns
        for (x = col; x < col + len; x++) {
            own_field->grid[row][x] = fillSize;
        }
        break;
    }
    
    //update boatLives parameter
    switch (boat_type) {
    case FIELD_BOAT_TYPE_SMALL:
        own_field->smallBoatLives = FIELD_BOAT_SIZE_SMALL;
        break;
    case FIELD_BOAT_TYPE_MEDIUM:
        own_field->mediumBoatLives = FIELD_BOAT_SIZE_MEDIUM;
        break;
    case FIELD_BOAT_TYPE_LARGE:
        own_field->largeBoatLives = FIELD_BOAT_SIZE_LARGE;
        break;
    case FIELD_BOAT_TYPE_HUGE:
        own_field->hugeBoatLives = FIELD_BOAT_SIZE_HUGE;
        break;
    }
    
    return SUCCESS;
}

SquareStatus FieldRegisterEnemyAttack(Field *own_field, GuessData *opp_guess)
{
    //store data at the field position indicated by opp_guess before attack
    int beforeAtk = own_field->grid[opp_guess->row][opp_guess->col];
    
    //check own field cell based on opponent's guess
    switch (own_field->grid[opp_guess->row][opp_guess->col]) {
    case FIELD_SQUARE_SMALL_BOAT:
        //update with a hit
        own_field->grid[opp_guess->row][opp_guess->col] = FIELD_SQUARE_HIT;
        
        //decrement smallBoatLives
        own_field->smallBoatLives--;
        
        //if there are smallBoatLives remaining
        if (own_field->smallBoatLives != 0) {
            opp_guess->result = RESULT_HIT;
        } else {
            //sink small boat
            opp_guess->result = RESULT_SMALL_BOAT_SUNK;
        }
        break;
    case FIELD_SQUARE_MEDIUM_BOAT:
        //update with a hit
        own_field->grid[opp_guess->row][opp_guess->col] = FIELD_SQUARE_HIT;
        
        //decrement mediumBoatLives
        own_field->mediumBoatLives--;
        
        //if there are mediumBoatLives remaining
        if (own_field->mediumBoatLives != 0) {
            opp_guess->result = RESULT_HIT;
        } else {
            //sink medium boat
            opp_guess->result = RESULT_MEDIUM_BOAT_SUNK;
        }
        break;
    case FIELD_SQUARE_LARGE_BOAT:
        //update with a hit
        own_field->grid[opp_guess->row][opp_guess->col] = FIELD_SQUARE_HIT;
        
        //decrement largeBoatLives
        own_field->largeBoatLives--;
        
        //if there are largeBoatLives remaining
        if (own_field->largeBoatLives != 0) {
            opp_guess->result = RESULT_HIT;
        } else {
            //sink large boat
            opp_guess->result = RESULT_LARGE_BOAT_SUNK;
        }
        break;
    case FIELD_SQUARE_HUGE_BOAT:
        //update with a hit
        own_field->grid[opp_guess->row][opp_guess->col] = FIELD_SQUARE_HIT;
        
        //decrement hugeBoatLives
        own_field->hugeBoatLives--;
        
        //if there are hugeBoatLives remaining
        if (own_field->hugeBoatLives != 0) {
            opp_guess->result = RESULT_HIT;
        } else {
            //sink huge boat
            opp_guess->result = RESULT_HUGE_BOAT_SUNK;
        }
        break;
    default:
        //if opponent's guess does not contain a ship, update with a miss
        own_field->grid[opp_guess->row][opp_guess->col] = FIELD_SQUARE_MISS;
        opp_guess->result = RESULT_MISS;
        break;
    }
    
    return beforeAtk;
}

SquareStatus FieldUpdateKnowledge(Field *opp_field, const GuessData *own_guess)
{
    //store data at the field position indicated by own_guess before attack
    int beforeAtk = opp_field->grid[own_guess->row][own_guess->col];
    
    //check opponent's field cell based on own guess
    switch (own_guess->result) {
    case RESULT_HIT:
        //update with a hit
        opp_field->grid[own_guess->row][own_guess->col] = FIELD_SQUARE_HIT;
        break;
    case RESULT_MISS:
        //update with a miss
        opp_field->grid[own_guess->row][own_guess->col] = RESULT_MISS;
        break;
    case RESULT_SMALL_BOAT_SUNK:
        //update with a hit
        opp_field->grid[own_guess->row][own_guess->col] = FIELD_SQUARE_HIT;
        
        //clear small boat lives
        opp_field->smallBoatLives = 0;
        break;
    case RESULT_MEDIUM_BOAT_SUNK:
        //update with a hit
        opp_field->grid[own_guess->row][own_guess->col] = FIELD_SQUARE_HIT;
        
        //clear medium boat lives
        opp_field->mediumBoatLives = 0;
        break;
    case RESULT_LARGE_BOAT_SUNK:
        //update with a hit
        opp_field->grid[own_guess->row][own_guess->col] = FIELD_SQUARE_HIT;
        
        //clear large boat lives
        opp_field->largeBoatLives = 0;
        break;
    case RESULT_HUGE_BOAT_SUNK:
        //update with a hit
        opp_field->grid[own_guess->row][own_guess->col] = FIELD_SQUARE_HIT;
        
        //clear huge boat lives
        opp_field->hugeBoatLives = 0;
        break;
    }

    return beforeAtk;
}

uint8_t FieldGetBoatStates(const Field *f)
{
    //assume all boats are alive
    uint8_t boatStates = 0x0F;
    
    //if small boat has no lives remaining
    if (f->smallBoatLives <= 0) {
        boatStates ^= FIELD_BOAT_STATUS_SMALL;
    }
    
    //if medium boat has no lives remaining
    if (f->mediumBoatLives <= 0) {
        boatStates ^= FIELD_BOAT_STATUS_MEDIUM;
    }
    
    //if large boat has no lives remaining
    if (f->largeBoatLives <= 0) {
        boatStates ^= FIELD_BOAT_STATUS_LARGE;
    }
    
    //if huge boat has no lives remaining
    if (f->hugeBoatLives <= 0) {
        boatStates ^= FIELD_BOAT_STATUS_HUGE;
    }
    
    return boatStates;
}

uint8_t FieldAIPlaceAllBoats(Field *own_field)
{
    int randomRow;
    int randomCol;
    int randomDir;
    
    uint8_t smallBoatPlaced = FALSE;
    uint8_t mediumBoatPlaced = FALSE;
    uint8_t largeBoatPlaced = FALSE;
    uint8_t hugeBoatPlaced = FALSE;
    
    //while all of the boats have not been placed
    while (!smallBoatPlaced || !mediumBoatPlaced || !largeBoatPlaced || !hugeBoatPlaced) {
        //generate random row, column, and direction
        randomRow = rand() % FIELD_ROWS;
        randomCol = rand() % FIELD_COLS;
        randomDir = rand() % 2;

        //randomDir will be set randomly as 0 or 1,
        //say 0 as south and 1 as east to randomly find a direction
        if (randomDir == 0) {
            randomDir = FIELD_DIR_SOUTH;
        } else if (randomDir == 1) {
            randomDir = FIELD_DIR_EAST;
        }
        
        //if the small boat has not been placed
        if (!smallBoatPlaced) {
            //if able to place small boat at randomly selected coordinates
            if (FieldAddBoat(own_field, randomRow, randomCol, randomDir, FIELD_BOAT_TYPE_SMALL)) {
                smallBoatPlaced = TRUE;
                continue;
            }
        }
        
        //if the medium boat has not been placed
        if (!mediumBoatPlaced) {
            //if able to place medium boat at randomly selected coordinates
            if (FieldAddBoat(own_field, randomRow, randomCol, randomDir, FIELD_BOAT_TYPE_MEDIUM)) {
                mediumBoatPlaced = TRUE;
                continue;
            }
        }
        
        //if the large boat has not been placed
        if (!largeBoatPlaced) {
            //if able to place large boat at randomly selected coordinates
            if (FieldAddBoat(own_field, randomRow, randomCol, randomDir, FIELD_BOAT_TYPE_LARGE)) {
                largeBoatPlaced = TRUE;
                continue;
            }
        }
        
        //if the huge boat has not been placed
        if (!hugeBoatPlaced) {
            //if able to place huge boat at randomly selected coordinates
            if (FieldAddBoat(own_field, randomRow, randomCol, randomDir, FIELD_BOAT_TYPE_HUGE)) {
                hugeBoatPlaced = TRUE;
                continue;
            }
        }
    }
    
    //if all boats have been placed, return SUCESS, else return an error
    if (smallBoatPlaced && mediumBoatPlaced && largeBoatPlaced && hugeBoatPlaced) {
        return SUCCESS;
    } else {
        return STANDARD_ERROR;
    }
}

GuessData FieldAIDecideGuess(const Field *opp_field)
{
    static GuessData guess;
    int randomRow;
    int randomCol;
    
    uint8_t squareKnown = TRUE;
    
    //while the randomly guessed square is already known
    while (squareKnown) {
        //generate random row and column
        randomRow = rand() % FIELD_ROWS;
        randomCol = rand() % FIELD_COLS;
        
        //if randomly guessed square is unknown
        if (opp_field->grid[randomRow][randomCol] == FIELD_SQUARE_UNKNOWN) {
            guess.row = randomRow;
            guess.col = randomCol;
            squareKnown = FALSE;
        }
    }
    
    return guess;
}