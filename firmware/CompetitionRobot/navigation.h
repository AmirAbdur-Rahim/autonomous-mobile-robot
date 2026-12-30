#pragma once
enum class Route { idle, moving, pause, finished, fault };
enum class Fault { none, segmentTimeout, leftStall, rightStall };
Route routeState();
Fault routeFault();
int routeStage();
void runAuto();
void routeTick();
void routeCancel();
