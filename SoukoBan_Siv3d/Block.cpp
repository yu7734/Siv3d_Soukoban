#include "Block.h"

Block::Block(int x, int y) : Object(x, y) {
	textures = { Texture{ U"example/Images/block_01.png" } };
}

void Block::Move() {
	
}

bool Block::OnTarget(Grid<int32> csv) {
	if (csv[currentPosition] == 2) {
		return true;
	}
	return false;
}
