#include <stdio.h>
#include <stdlib.h>
#include "Agent.h"
#include "Uart1.h"
#include "BOARD.h"

int main (void) {
    BOARD_Init();
    printf("Agent.c Test Harness:\n");
    
    //AgentInit tests
    int initTest = AgentGetState();
    int initExpected = AGENT_STATE_START;
    
    printf("\nTesting AgentInit():\n");
    
    //initialize test fields
    AgentInit();
    
    //test if AgentInit sets state to AGENT_STATE_START
    printf("Does AgentInit initialize correctly:\n");
    
    if (initTest == initExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //AgentRun tests
    printf("\nTesting AgentRun():\n");
    
    //test if AgentRun sets state to AGENT_STATE_START for BB_EVENT_RESET_BUTTON
    printf("Does AgentRun update the state correctly for BB_EVENT_RESET_BUTTON:\n");
    printf("Should also display a new game message below:\n____________________\n");
    
    BB_Event runResetTest;
    runResetTest.type = BB_EVENT_RESET_BUTTON;
    int runResetExpected = AGENT_STATE_START;
    AgentRun(runResetTest);   
    
    
    printf("\n____________________\n");
    
    if (AgentGetState() == runResetExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_CHALLENGING for BB_EVENT_START_BUTTON
    printf("Does AgentRun update the state correctly for BB_EVENT_START_BUTTON:\n");
    
    //set state to start
    AgentSetState(AGENT_STATE_START);
    
    BB_Event runStartTest;
    runStartTest.type = BB_EVENT_START_BUTTON;
    int runStartExpected = AGENT_STATE_CHALLENGING;
    AgentRun(runStartTest);
    
    if (AgentGetState() == runStartExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_ACCEPTING for BB_EVENT_CHA_RECEIVED
    printf("Does AgentRun update the state correctly for BB_EVENT_CHA_RECEIVED:\n");
    
    //set state to start
    AgentSetState(AGENT_STATE_START);
    
    BB_Event runChaRecTest;
    runChaRecTest.type = BB_EVENT_CHA_RECEIVED;
    int runChaRecExpected = AGENT_STATE_ACCEPTING;
    AgentRun(runChaRecTest);
    
    if (AgentGetState() == runChaRecExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_WAITING_TO_SEND or AGENT_STATE_DEFENDING
    //for BB_EVENT_ACC_RECEIVED
    printf("Does AgentRun update the state correctly for BB_EVENT_ACC_RECEIVED:\n");
    
    //set state to challenging
    AgentSetState(AGENT_STATE_CHALLENGING);
    
    BB_Event runAccRecTest;
    runAccRecTest.type = BB_EVENT_ACC_RECEIVED;
    int runAccRecExpected1 = AGENT_STATE_WAITING_TO_SEND;
    int runAccRecExpected2 = AGENT_STATE_DEFENDING;
    AgentRun(runAccRecTest);
    
    if ((AgentGetState() == runAccRecExpected1) || (AgentGetState() == runAccRecExpected2)){
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_ATTACKING or AGENT_STATE_DEFENDING
    //for BB_EVENT_REV_RECEIVED when cheating is not detected
    printf("Does AgentRun update the state correctly for BB_EVENT_REV_RECEIVED:\n");
    
    //set state to accepting
    AgentSetState(AGENT_STATE_ACCEPTING);
    
    BB_Event runRevRecTest;
    runRevRecTest.type = BB_EVENT_REV_RECEIVED;
    int runRevRecExpected1 = AGENT_STATE_ATTACKING;
    int runRevRecExpected2 = AGENT_STATE_DEFENDING;
    AgentRun(runRevRecTest);
    
    if ((AgentGetState() == runRevRecExpected1) || (AgentGetState() == runRevRecExpected2)){
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_END_SCREEN or AGENT_STATE_WAITING_TO_SEND
    //for BB_EVENT_SHO_RECEIVED
    printf("Does AgentRun update the state correctly for BB_EVENT_SHO_RECEIVED:\n");
    
    //set state to defending
    AgentSetState(AGENT_STATE_DEFENDING);
    
    BB_Event runShoRecTest;
    runShoRecTest.type = BB_EVENT_SHO_RECEIVED;
    int runShoRecExpected1 = AGENT_STATE_END_SCREEN;
    int runShoRecExpected2 = AGENT_STATE_WAITING_TO_SEND;
    AgentRun(runShoRecTest);
    
    if ((AgentGetState() == runShoRecExpected1) || (AgentGetState() == runShoRecExpected2)){
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_END_SCREEN or AGENT_STATE_DEFENDING
    //for BB_EVENT_RES_RECEIVED
    printf("Does AgentRun update the state correctly for BB_EVENT_RES_RECEIVED:\n");
    
    //set state to attacking
    AgentSetState(AGENT_STATE_ATTACKING);
    
    BB_Event runResRecTest;
    runResRecTest.type = BB_EVENT_RES_RECEIVED;
    int runResRecExpected1 = AGENT_STATE_END_SCREEN;
    int runResRecExpected2 = AGENT_STATE_DEFENDING;
    AgentRun(runResRecTest);
    
    if ((AgentGetState() == runResRecExpected1) || (AgentGetState() == runResRecExpected2)){
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentRun sets state to AGENT_STATE_ATTACKING for BB_EVENT_MESSAGE_SENT
    printf("Does AgentRun update the state correctly for BB_EVENT_MESSAGE_SENT:\n");
    
    //set state to waiting to send
    AgentSetState(AGENT_STATE_WAITING_TO_SEND);
    
    BB_Event runSentTest;
    runSentTest.type = BB_EVENT_MESSAGE_SENT;
    int runSentExpected = AGENT_STATE_ATTACKING;
    AgentRun(runSentTest);
    
    if (AgentGetState() == runSentExpected){
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //AgentGetState and AgentSetState tests
    //set state to AGENT_STATE_START
    AgentSetState(AGENT_STATE_START);
    int getStateStartTest = AgentGetState();
    int getStateStartExpected = AGENT_STATE_START;
    
    //set state to AGENT_STATE_CHALLENGING
    AgentSetState(AGENT_STATE_CHALLENGING);
    int getStateChaTest = AgentGetState();
    int getStateChaExpected = AGENT_STATE_CHALLENGING;
    
    //set state to AGENT_STATE_ACCEPTING
    AgentSetState(AGENT_STATE_ACCEPTING);
    int getStateAccTest = AgentGetState();
    int getStateAccExpected = AGENT_STATE_ACCEPTING;
    
    //set state to AGENT_STATE_ATTACKING
    AgentSetState(AGENT_STATE_ATTACKING);
    int getStateAtkTest = AgentGetState();
    int getStateAtkExpected = AGENT_STATE_ATTACKING;
    
    //set state to AGENT_STATE_DEFENDING
    AgentSetState(AGENT_STATE_DEFENDING);
    int getStateDefTest = AgentGetState();
    int getStateDefExpected = AGENT_STATE_DEFENDING;
    
    //set state to AGENT_STATE_WAITING_TO_SEND
    AgentSetState(AGENT_STATE_WAITING_TO_SEND);
    int getStateWaitTest = AgentGetState();
    int getStateWaitExpected = AGENT_STATE_WAITING_TO_SEND;
    
    //set state to AGENT_STATE_END_SCREEN
    AgentSetState(AGENT_STATE_END_SCREEN);
    int getStateEndTest = AgentGetState();
    int getStateEndExpected = AGENT_STATE_END_SCREEN;
    
    printf("\nTesting AgentGetState() and AgentSetState():\n");
    
    //test if AgentGetState returns correctly when state is AGENT_STATE_START
    //test if AgentSetState correctly sets state to AGENT_STATE_START
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_START:\n"
            "using AgentSetState:\n");
    
    if (getStateStartTest == getStateStartExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is AGENT_STATE_CHALLENGING
    //test if AgentSetState correctly sets state to AGENT_STATE_CHALLENGING
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_CHALLENGING:\n"
            "using AgentSetState:\n");
    
    if (getStateChaTest == getStateChaExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is AGENT_STATE_ACCEPTING
    //test if AgentSetState correctly sets state to AGENT_STATE_ACCEPTING
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_ACCEPTING:\n"
            "using AgentSetState:\n");
    
    if (getStateAccTest == getStateAccExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is set to AGENT_STATE_ATTACKING
    //test if AgentSetState correctly sets state to AGENT_STATE_ATTACKING
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_ATTACKING\n"
            "using AgentSetState:\n");
    
    if (getStateAtkTest == getStateAtkExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is set to AGENT_STATE_DEFENDING
    //test if AgentSetState correctly sets state to AGENT_STATE_DEFENDING
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_DEFENDING\n"
            "using AgentSetState:\n");
    
    if (getStateDefTest == getStateDefExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is AGENT_STATE_WAITING_TO_SEND
    //test if AgentSetState correctly sets state to AGENT_STATE_WAITING_TO_SEND
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_WAITING_TO_SEND:\n"
            "using AgentSetState:\n");
    
    if (getStateWaitTest == getStateWaitExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
    
    //test if AgentGetState returns correctly when state is set to AGENT_STATE_END_SCREEN
    //test if AgentSetState correctly sets state to AGENT_STATE_END_SCREEN
    printf("Does AgentGetState return correctly when state is set to AGENT_STATE_END_SCREEN\n"
            "using AgentSetState:\n");
    
    if (getStateEndTest == getStateEndExpected) {
        printf("\tPassed!\n");
    } else {
        printf("\tFailed!\n");
    }
}