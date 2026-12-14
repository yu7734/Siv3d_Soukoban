#include "Player.h"
#include "Block.h"

Player::Player(int x, int y) : Object(x, y), m_isClear(false) {
	textures = { Texture{ U"example/Images/player_04.png" },
		Texture{ U"example/Images/player_01.png" },
		Texture{ U"example/Images/player_15.png" },
		Texture{ U"example/Images/player_13.png" } };
}

//移動処理
void Player::Move() {
	if (m_isClear) return;//クリアしていたら操作不可
	if (KeyLeft.down() || KeyA.down()) {
		direction = LEFT;
		nextPosition += GetNextVector(direction);//左に1マス移動
	}
	else if (KeyRight.down() || KeyD.down()) {
		direction = RIGHT;
		nextPosition += GetNextVector(direction);
	}
	else if (KeyUp.down() || KeyW.down()) {
		direction = UP;
		nextPosition += GetNextVector(direction);
	}
	else if (KeyDown.down() || KeyS.down()) {
		direction = DOWN;
		nextPosition += GetNextVector(direction);
	}
}

bool Player::NextPosition(Grid<int32> csvPath, Array<Block>& blocks) {

	const Point before = currentPosition;

	//移動先が壁の場合
	if (csvPath[nextPosition] == 1) {
		//nextPositionを現在の座標にする
		nextPosition = currentPosition;
	}
	for (int i = 0; i < blocks.size(); ++i) {
		//移動先がブロックの場合
		if (nextPosition == blocks[i].GetCurrentPosition()) {
			Point blockNext = nextPosition + GetNextVector(direction);

			//ブロックの先が押せるか調べる
			bool canPush = true;
			//先が壁か
			if (csvPath[blockNext] == 1) {
				canPush = false;
			}

			//先がブロックか
			for (int j = 0; j < blocks.size(); ++j) {
				if (blockNext == blocks[j].GetCurrentPosition()) {
					canPush = false;
				}
			}

			//調べ終わったら実行
			if (canPush) {
				blocks[i].SetCurrentPosition(blockNext);
				currentPosition = nextPosition;

			}
			//ブロックの先が押せない場合
			else {
				nextPosition = currentPosition;
			}
			break; //該当ブロックは1つだけなので抜ける
		}
	}

	//移動が発生する場合
	if (currentPosition != nextPosition) {
		//歩行の進歩を戻す
		currentPosition = nextPosition;
	}

	//移動が成功していれば返す（moveCount用に）
	return currentPosition != before;
}

//プレイヤーの方向に応じて描画
void Player::Draw() const {
	switch (direction)
	{
	case UP:
		textures[UP].draw(currentPosition.x * Map::Get_MAP_CHIP_SIZE() + Scene::Width() / 5,
				 currentPosition.y * Map::Get_MAP_CHIP_SIZE() + Scene::Height() / 5);
		break;
	case DOWN:
		textures[DOWN].draw(currentPosition.x * Map::Get_MAP_CHIP_SIZE() + Scene::Width() / 5,
				 currentPosition.y * Map::Get_MAP_CHIP_SIZE() + Scene::Height() / 5);
		break;
	case LEFT:
		textures[LEFT].draw(currentPosition.x * Map::Get_MAP_CHIP_SIZE() + Scene::Width() / 5,
				 currentPosition.y * Map::Get_MAP_CHIP_SIZE() + Scene::Height() / 5);
		break;
	case RIGHT:
		textures[RIGHT].draw(currentPosition.x * Map::Get_MAP_CHIP_SIZE() + Scene::Width() / 5,
				 currentPosition.y * Map::Get_MAP_CHIP_SIZE() + Scene::Height() / 5);
		break;
	}
}

int16 Player::GetDirection() { return direction; }

void Player::SetIsClear(bool set) { m_isClear = set; }
