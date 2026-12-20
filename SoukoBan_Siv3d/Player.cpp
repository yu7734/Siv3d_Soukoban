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

	//キーに応じて向き変更
	if (KeyLeft.down() || KeyA.down())      direction = LEFT;
	else if (KeyRight.down() || KeyD.down())direction = RIGHT;
	else if (KeyUp.down() || KeyW.down())   direction = UP;
	else if (KeyDown.down() || KeyS.down()) direction = DOWN;
	else return;

	//向きに応じて次の移動先を変更
	nextPosition = currentPosition + GetNextVector(direction);

	//SE再生
	walkSE.playOneShot();
}

bool Player::TryMove(Grid<int32> csvPath, Array<Block>& blocks) {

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
	int32 size = Map::Get_MAP_CHIP_SIZE();
	textures[direction].draw(currentPosition.x * size + Scene::Width() / 5,
		currentPosition.y * size + Scene::Height() / 5);
}

int16 Player::GetDirection() { return direction; }

void Player::SetIsClear(bool set) { m_isClear = set; }
