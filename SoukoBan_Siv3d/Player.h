#pragma once
#include "Object.h"
#include "Block.h"

class Player : public Object {
public:
	Player(int x, int y);

	void Move() override;
	void Draw() const override;

	bool TryMove(Grid<int32> csv, Array<Block>& blocks);

	int16 GetDirection();

	void SetIsClear(bool set);

private:
	bool m_isClear;

	//SE読み込み
	const Audio walkSE{ U"example/Audio/SE/カーソル移動3.mp3" };
};
