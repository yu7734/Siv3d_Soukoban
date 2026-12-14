#pragma once
#include "Object.h"
#include "Block.h"

class Player : public Object {
public:
	Player(int x, int y);

	void Move() override;
	void Draw() const override;

	bool NextPosition(Grid<int32> csv, Array<Block>& blocks);

	int16 GetDirection();

	void SetIsClear(bool set);

private:
	bool m_isClear;
};
