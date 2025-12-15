#include <stdio.h>
#include <stdlib.h>
#include "Field.h"
#include "Uart1.h"
#include "BOARD.h"

//representation of own field and knowledge of opponent's field
static Field ownField;
static Field ownKnowledge;

//representation of opponent's field and knowledge their knowledge of own field
static Field oppField;
static Field oppKnowledge;

static GuessData guess;

int main(void) {
    BOARD_Init();
    printf("Field.c Test Harness:\n");
    
    //FieldInit tests
    printf("\nTesting FieldInit():\n");
    
    //initialize test fields
    FieldInit(&ownField, &ownKnowledge);
    
    //print initialized test fields
    printf("Should print 6x10 fields\nOwn field should be filled with 0s"
            "\nOpponent field should be filled with 5s\n\n");
    FieldPrint_UART(&ownField, &ownKnowledge);
    
    //FieldGetSquareStatus tests
    int getStatusInvalidTest = FieldGetSquareStatus(&ownField, 7, 11);
    int getStatusInvalidExpected = FIELD_SQUARE_INVALID;
    int getStatusValidTest = FieldGetSquareStatus(&ownField, 3, 5);
    int getStatusValidExpected = FIELD_SQUARE_EMPTY;
    
    printf("\nTesting FieldGetSquareStatus:\n");
    
    //test if FieldGetSquareStatus returns correctly for invalid inputs
    printf("Does FieldGetSquareStatus return correctly for invalid inputs:\n");
    
    if (getStatusInvalidTest == getStatusInvalidExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if FieldGetSquareStatus returns correctly for valid inputs
    printf("Does FieldGetSquareStatus return correctly for valid inputs:\n");
    
    if (getStatusValidTest == getStatusValidExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //FieldSetSquareStatus tests
    int setStatusReturnTest = FieldSetSquareStatus(&ownField, 3, 5, FIELD_SQUARE_SMALL_BOAT);
    int setStatusReturnExpected = FIELD_SQUARE_EMPTY;
    int setStatusModTest = FieldGetSquareStatus(&ownField, 3, 5);
    int setStatusModExpected = FIELD_SQUARE_SMALL_BOAT;
    
    printf("\nTesting FieldSetSquareStatus:\n");
    
    //test if FieldSetSquareStatus returns correctly
    printf("Does FieldSetSquareStatus return correctly:\n");
    
    if (setStatusReturnTest == setStatusReturnExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if FieldSetSquareStatus modifies specified field location correctly
    printf("Does FieldSetSquareStatus modify the specified field location correctly:\n");
    
    if (setStatusModTest == setStatusModExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //FieldAddBoat tests
    printf("\nTesting FieldAddBoat:\n");
    
    //clear field
    FieldInit(&ownField, &ownKnowledge);
    
    //print expected output
    printf("Should print similar to:\n");
    printf("    0 1 2 3 4 5 6 7 8 9\n   ---------------------\n"
            "0 [ 3 3 3 . . . 3 . . . ]\n1 [ 4 4 4 4 . . 3 . . . ]\n"
            "2 [ . . . . . . 3 . . . ]\n3 [ . . . . . . . . . . ]\n"
            "4 [ . . . . . . . . . . ]\n5 [ . . . . . . . . . . ]\n\n");
    
    //place ships
    FieldAddBoat(&ownField, 0, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_SMALL);
    FieldAddBoat(&ownField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_MEDIUM);
    FieldAddBoat(&ownField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_HUGE);
    FieldAddBoat(&ownField, 0, 6, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_SMALL);
    
    //print result
    printf("Does print (only check own field):\n");
    FieldPrint_UART(&ownField, &ownKnowledge);
    
    //FieldRegisterEnemyAttack tests
    guess.row = 0;
    guess.col = 0;
    int regAttackReturnTest = FieldRegisterEnemyAttack(&ownField, &guess);
    int regAttackReturnExpected = FIELD_SQUARE_SMALL_BOAT;
    int regAttackUpdateFTest = FieldGetSquareStatus(&ownField, 0, 0);
    int regAttackUpdateFExpected = FIELD_SQUARE_HIT;
    int regAttackUpdateGTest = guess.result;
    int regAttackUpdateGExpected = RESULT_HIT;
    int regAttackLivesTest = ownField.smallBoatLives;
    int regAttackLivesExpected = 2;
    
    printf("\nTesting FieldRegisterEnemyAttack:\n");
    
    //test if FieldRegisterEnemyAttack returns correctly
    //should return data stored at specified field position before attack
    printf("Does FieldRegisterEnemyAttack return correctly:\n");
    
    if (regAttackReturnTest == regAttackReturnExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if FieldRegisterEnemyAttack updates 'f' correctly
    printf("Does FieldRegisterEnemyAttack update 'f' correctly:\n");
    
    if (regAttackUpdateFTest == regAttackUpdateFExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if FieldRegisterEnemyAttack updates 'gData' correctly
    printf("Does FieldRegisterEnemyAttack update 'gData' correctly:\n");
    
    if (regAttackUpdateGTest == regAttackUpdateGExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if FieldRegisterEnemyAttack reduces lives for boats hit by attack
    printf("Does FieldRegisterEnemyAttack reduce lives for boats hit by attack:\n");
    
    if (regAttackLivesTest == regAttackLivesExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //FieldUpdateKnowledge tests
    //initialize opponent's fields
    FieldInit(&oppField, &oppKnowledge);
    
    //place ships on opponent's field
    FieldAddBoat(&oppField, 0, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_SMALL);
    FieldAddBoat(&oppField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_MEDIUM);
    FieldAddBoat(&oppField, 1, 0, FIELD_DIR_EAST, FIELD_BOAT_TYPE_HUGE);
    FieldAddBoat(&oppField, 0, 6, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_SMALL);
    
    //register hit on opponent's field at (0, 1)
    guess.row = 0;
    guess.col = 1;
    FieldRegisterEnemyAttack(&oppField, &guess);
    //update own knowledge of opponent's field
    FieldUpdateKnowledge(&ownKnowledge, &guess);
    
    //register hit on opponent's field at (1, 2)
    guess.row = 1;
    guess.col = 2;
    FieldRegisterEnemyAttack(&oppField, &guess);
    //update own knowledge of opponent's field
    FieldUpdateKnowledge(&ownKnowledge, &guess);
    
    //register hit on opponent's field at (4, 3)
    guess.row = 4;
    guess.col = 3;
    FieldRegisterEnemyAttack(&oppField, &guess);
    //update own knowledge of opponent's field
    FieldUpdateKnowledge(&ownKnowledge, &guess);
    
    printf("\nTesting FieldUpdateKnowledge:\n");
    
    //test if FieldUpdateKnowledge updates field representing knowledge of opponent's field
    printf("Does FieldUpdateKnowledge update knowledge of opponent's field:\n");
    printf("Field representing knowledge of opponent's field (second field),\n"
            "should have a 6 at coordinates (0, 1) and (1, 2) representing a hit,\n"
            "and a 0 at coordinates (4, 3) representing a miss:\n\n");
    
    FieldPrint_UART(&ownField, &ownKnowledge);
    
    //FieldGetBoatStates tests
    //clear field
    FieldInit(&ownField, &ownKnowledge);
    
    //add all 4 boats
    FieldAddBoat(&ownField, 0, 0, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_SMALL);
    FieldAddBoat(&ownField, 0, 2, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_MEDIUM);
    FieldAddBoat(&ownField, 0, 4, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_LARGE);
    FieldAddBoat(&ownField, 0, 8, FIELD_DIR_SOUTH, FIELD_BOAT_TYPE_HUGE);
    
    int getStatesAllAliveTest = FieldGetBoatStates(&ownField);
    int getStatesAllAliveExpected = 0x0F;
    
    printf("\nTesting FieldUpdateKnowledge:\n");

    //test if FieldGetBoatStates returns correctly for all 4 boats alive
    printf("Does FieldUpdateKnowledge return correctly when all 4 boats are alive:\n");
    
    if (getStatesAllAliveTest == getStatesAllAliveExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test for alternative cases
    //when only huge and medium boats are alive
    
    //kill small boat
    for (int i = 0; i < 3; i++) {
        guess.row = i;
        guess.col = 0;
        FieldRegisterEnemyAttack(&ownField, &guess);
    }
    
    //kill large boat
    for (int i = 0; i < 5; i++) {
        guess.row = i;
        guess.col = 4;
        FieldRegisterEnemyAttack(&ownField, &guess);
    }
    
    int getStatesAltTest = FieldGetBoatStates(&ownField);
    int getStatesAltExpected = 0x0A;
    
    //test if FieldGetBoatStates returns correctly when only huge and medium boats are alive
    printf("Does FieldUpdateKnowledge return correctly for alternative cases:\n");
    
    if (getStatesAltTest == getStatesAltExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //FieldAIPlaceAllBoats tests
    //clear field
    FieldInit(&oppField, &oppKnowledge);
    
    printf("\nTesting FieldAIPlaceAllBoats:\n");
    
    printf("Does FieldAIPlaceAllBoats randomly place all boats (check first field):\n");
    
    FieldAIPlaceAllBoats(&oppField);
    
    //print randomly place boats
    FieldPrint_UART(&oppField, &oppKnowledge);
    
    //FieldAIDecideGuess tests
    guess = FieldAIDecideGuess(&ownKnowledge);
    int guessRow = guess.row;
    int guessCol = guess.col;
    
    printf("\nTesting FieldAIDecideGuess:\n");
    
    printf("Does FieldAIDecideGuess randomly guess a row:\n");
    printf("Should print a random row (0-5):\n\t%d\n", guessRow);

    printf("\nDoes FieldAIDecideGuess randomly guess a column:\n");
    printf("Should print a random column (0-9):\n\t%d", guessCol);
    
    while(1);
}