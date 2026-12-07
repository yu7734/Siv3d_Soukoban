# include "Game.h"

Game::Game(const InitData& init): IScene{ init }, gameClear(init) {
	for (int i = 0; i < map->Get_Block_Start().size(); ++i) {
		//emplace_backで空の配列に要素を増やし、その中にデータを入れる（コピーは省いて）
		blocks.emplace_back(map->Get_Block_Start()[i].x, map->Get_Block_Start()[i].y);//ブロックのスタート位置を代入
	}
}

void Game::update() {

	player->Move();
	player->NextPosition(csvPath, blocks);
	if (CheckClear(blocks)) {
		player->SetIsClear(true);
		gameClear.updateGameClear();
	}

}

void Game::draw() const {

	map->DrawMap();

	player->Draw();

	for (const auto& block : blocks) {
		block.Draw();
	}

	gameClear.DrawGameClear();
}

//ブロックを全てゴールに配置したか?
bool Game::CheckClear(Array<Block>& blocks) const {
	for (int i = 0; i < blocks.size(); ++i) {
		if (!blocks[i].OnTarget(csvPath)) {
			return false;
		}
	}
	return true;
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
