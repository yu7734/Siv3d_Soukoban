#include "Block.h"

Block::Block(int x, int y) : Object(x, y) {
	texture = Texture{ U"example/Images/block_01.png" };
}

void Block::Move() {
	
}

bool Block::OnTarget(Grid<int32> csv) {
	if (csv[currentPosition] == 2) {
		Print << currentPosition;
		return true;
	}
	return false;
}
