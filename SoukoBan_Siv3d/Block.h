#pragma once
#include "Object.h"
#include "Map.h"

class Block : public Object {
public:
	Block(int x, int y);

	void Move() override;

	bool OnTarget(Grid<int32> csv);

private:

};
