#include <stdio.h>
#include <stdlib.h>

#include "Agent.h"
#include "BattleBoats.h"
#include "BOARD.h"
#include "Buttons.h"
#include "CircularBuffer.h"
#include "Field.h"
#include "FieldOled.h"
#include "Message.h"
#include "Negotiation.h"
#include "Oled.h"
#include "OledDriver.h"
#include "Uart1.h"

static AgentState state; //store state of Agent state machine
static int turnCount; //store number of turns into game
static int oledTurn; //store whose turn (none, mine, theirs)

static Field ownField; //field representing agent's field
static Field oppField; //field representing opponent's field

//will store randomly generated secret number for negotiation
static NegotiationData secretNum;

//will store commitment number received from challenger
static NegotiationData commitReceived;

//will store message struct to be returned and sent to opponent
static Message message; 

#define RANDOM_RANGE 0xFFFF
#define NO_BOATS_ALIVE 0x00

void AgentInit(void)
{
    //set start state of Agent state machine
    state = AGENT_STATE_START;
    
    //set turn counter to 0
    turnCount = 0;
    
    //set turn to none as it is before the start of the game
    oledTurn = FIELD_OLED_TURN_NONE;
}

Message AgentRun(BB_Event event)
{
    //check most recently detected event
    switch (event.type) {
    case BB_EVENT_START_BUTTON:
        //check if in start state
        if (state == AGENT_STATE_START) {
            //generate secret random number
            secretNum = rand() & RANDOM_RANGE;

            //generate commitment number
            message.param0 = NegotiationHash(secretNum);

            //send challenge
            message.type = MESSAGE_CHA;

            //initialize fields
            FieldInit(&ownField, &oppField);

            //place own boats
            FieldAIPlaceAllBoats(&ownField);

            //update state to challenging
            state = AGENT_STATE_CHALLENGING;
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_RESET_BUTTON:
        //reset all data
        AgentInit();
        message.type = MESSAGE_NONE;

        //display new game message
        OledClear(OLED_COLOR_BLACK);
        OledDrawString("This is BattleBoats!\nPress BTN4 to\nchallenge, or wait\nfor opponent.");
        OledUpdate();

        //update state to start
        state = AGENT_STATE_START;
        
        return message;
        
        break;
    case BB_EVENT_CHA_RECEIVED:
        //check if in start state
        if (state == AGENT_STATE_START) {
            //store received commitment number
            commitReceived = event.param0;
            
            //generate secret random number
            secretNum = rand() & RANDOM_RANGE;
            
            //send ACC
            message.param0 = secretNum;
            message.type = MESSAGE_ACC;
            
            //initialize fields
            FieldInit(&ownField, &oppField);

            //place own boats
            FieldAIPlaceAllBoats(&ownField);
            
            //update state to challenging
            state = AGENT_STATE_ACCEPTING;
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_ACC_RECEIVED:
        //check if in challenging state
        if (state == AGENT_STATE_CHALLENGING) {
            //send REV
            message.param0 = secretNum;
            message.type = MESSAGE_REV;
            
            //flip coin
            NegotiationOutcome coinFlip = NegotiateCoinFlip(secretNum, event.param0);
            
            //check coin flip
            if (coinFlip == HEADS) {
                //won coin flip so set state to waiting to send
                //and set turn to mine
                oledTurn = FIELD_OLED_TURN_MINE;
                state = AGENT_STATE_WAITING_TO_SEND;
            } else if (coinFlip == TAILS) {
                //lost coin flip so set state to defending
                //and set turn to theirs
                oledTurn = FIELD_OLED_TURN_THEIRS;
                state = AGENT_STATE_DEFENDING;
            }
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_REV_RECEIVED:
        //check if in accepting state
        if (state == AGENT_STATE_ACCEPTING) {
            //flip coin
            NegotiationOutcome coinFlip = NegotiateCoinFlip(event.param0, secretNum);
            
            //check if cheating is caught
            if (!NegotiationVerify(event.param0, commitReceived)) {
                //set message type for return to none
                message.type = MESSAGE_NONE;
                
                //display cheating caught message
                OledClear(OLED_COLOR_BLACK);
                OledDrawString("Cheating Detected!\nPress BTN1 to\nreset.");
                OledUpdate();
                
                //update state to end screen
                state = AGENT_STATE_END_SCREEN;
                
                return message;
            }
            
            //check coin flip
            if (coinFlip == TAILS) {
                //won coin flip so set turn to mine
                oledTurn = FIELD_OLED_TURN_MINE;
                
                //decide guess
                GuessData guessShot = FieldAIDecideGuess(&oppField);
                
                //send SHO
                message.param0 = guessShot.row;
                message.param1 = guessShot.col;
                message.type = MESSAGE_SHO;
                
                //update state to attacking
                state = AGENT_STATE_ATTACKING;
            } else if (coinFlip == HEADS) {
                //set message type for return to none
                message.type = MESSAGE_NONE;
                
                //lost coin flip so set turn to theirs
                oledTurn = FIELD_OLED_TURN_THEIRS;
                
                //update state to defending
                state = AGENT_STATE_DEFENDING;
            }
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_SHO_RECEIVED:
        //check if in defending state
        if (state == AGENT_STATE_DEFENDING) {
            //update own field based on enemy's attack
            GuessData oppGuess;
            oppGuess.row = event.param0;
            oppGuess.col = event.param1;
            
            FieldRegisterEnemyAttack(&ownField, &oppGuess);
            
            //send RES
            message.param0 = event.param0;
            message.param1 = event.param1;
            message.param2 = oppGuess.result;
            message.type = MESSAGE_RES;
            
            //if defeat
            if (FieldGetBoatStates(&ownField) == NO_BOATS_ALIVE) {
                //set message type for return to none
                message.type = MESSAGE_NONE;
                
                //display defeat message
                OledClear(OLED_COLOR_BLACK);
                OledDrawString("Defeat!\nPress BTN1 to\nreset.");
                OledUpdate();
                
                //update state to end screen
                state = AGENT_STATE_END_SCREEN;
                
                return message;
            } else {
                //set turn to mine
                oledTurn = FIELD_OLED_TURN_MINE;
                
                //update state to waiting to send
                state = AGENT_STATE_WAITING_TO_SEND;
            }
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_RES_RECEIVED:
        //check if in attacking state
        if (state == AGENT_STATE_ATTACKING) {
            //update record of enemy field
            GuessData ownGuess;
            ownGuess.row = event.param0;
            ownGuess.col = event.param1;
            ownGuess.result = event.param2;
            
            FieldUpdateKnowledge(&oppField, &ownGuess);
            
            //if victory
            if (FieldGetBoatStates(&oppField) == NO_BOATS_ALIVE) {
                //set message type for return to none
                message.type = MESSAGE_NONE;
                
                //display victory message
                OledClear(OLED_COLOR_BLACK);
                OledDrawString("Victory!\nPress BTN1 to\nreset.");
                OledUpdate();
                
                //update state to end screen
                state = AGENT_STATE_END_SCREEN;
                
                return message;
            } else {
                //set message type for return to none
                message.type = MESSAGE_NONE;
                
                //set turn to theirs
                oledTurn = FIELD_OLED_TURN_THEIRS;
                
                //update state to defending
                state = AGENT_STATE_DEFENDING;
            }
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_MESSAGE_SENT:
        //check if in waiting to send state
        if (state == AGENT_STATE_WAITING_TO_SEND) {
            //increment turn count
            turnCount++;
            
            //decide guess
            GuessData guessShot = FieldAIDecideGuess(&oppField);

            //send SHO
            message.param0 = guessShot.row;
            message.param1 = guessShot.col;
            message.type = MESSAGE_SHO;
            
            //update state to attacking
            state = AGENT_STATE_ATTACKING;
        } else {
            //set message type for return to none
            message.type = MESSAGE_NONE;
        }
        break;
    case BB_EVENT_ERROR:
        message.type = MESSAGE_ERROR;
        
        //display error message
        OledClear(OLED_COLOR_BLACK);
        OledDrawString("ERROR!");
        OledUpdate();
        
        break;
    case BB_EVENT_SOUTH_BUTTON:
        message.type = MESSAGE_NONE;
        break;
    case BB_EVENT_EAST_BUTTON:
        message.type = MESSAGE_NONE;
        break;
    case BB_EVENT_NO_EVENT:
        message.type = MESSAGE_NONE;
        break;
    }
    
    //update oled
    OledClear(OLED_COLOR_BLACK);
    FieldOledDrawScreen(&ownField, &oppField, oledTurn, turnCount);
    OledUpdate();
    
    return message;
}

AgentState AgentGetState(void)
{
    //return current state
    return state;
}

void AgentSetState(AgentState newState)
{
    //force agent into newState
    state = newState;
}