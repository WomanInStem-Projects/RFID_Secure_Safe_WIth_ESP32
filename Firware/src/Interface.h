#pragma once
#include "config.h"

void beginInterface();
void show(const char* message);
void signalDecision(bool granted, unsigned long now);
bool feedbackActive(unsigned long now);
void resetInput();
bool pollLine(String& line);
