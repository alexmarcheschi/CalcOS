#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <string>
using namespace std;

void ReciveInputMatrix(string Input);
void ReciveInputMatrixShifted(string Input);

void MultiBoxDialogInputCases(int CaseNumber, string ID);



void Number(float Number);
void Sign(string Sign);
void Equal();
void Shift();

void DownArrow();
void UpArrow();
void LeftArrow();
void RightArrow();

void Enter();
void Back();
void MenuUpdate();
void MenuBtn();


#endif 