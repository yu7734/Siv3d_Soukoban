# include "Game.h"

Game::Game(const InitData& init): IScene{ init },
gameClear(init), m_moveCount(0) {
	for (int i = 0; i < map->Get_Block_Start().size(); ++i) {
		//emplace_backで空の配列に要素を増やし、その中にデータを入れる（コピーは省いて）
		blocks.emplace_back(map->Get_Block_Start()[i].x, map->Get_Block_Start()[i].y);//ブロックのスタート位置を代入
	}
}

void Game::update() {

	player->Move();
	if (CheckClear(blocks)) {
		player->SetIsClear(true);
		gameClear.updateGameClear();
	}

	MoveCount();

	Reset();

}

void Game::draw() const {

	map->DrawMap();

	player->Draw();

	for (const auto& block : blocks) {
		block.Draw();
	}

	DrawMoveCount();

	DrawResetButton();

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

//リセット処理
void Game::Reset() {
	if (CheckClear(blocks)) return;

	m_ResetTransition.update(m_ResetButton.mouseOver());

	if (m_ResetButton.leftClicked() || KeyR.down()) {
		changeScene(SceneState::Game, 1s);
	}
}

//リセットボタン描画
void Game::DrawResetButton() const {
	m_ResetButton.draw(ColorF{ 1.0, m_ResetTransition.value() }).drawFrame(2);
	boldFont(U"Reset(R)").drawAt(18, m_ResetButton.center(), ColorF{ 0.1 });
}

//移動カウント
void Game::MoveCount() {

	//移動していればカウントする
	if (player->NextPosition(csvPath, blocks)) {
		++m_moveCount;
	}
}

//移動カウントテキスト描画
void Game::DrawMoveCount() const {
	boldFont(U"MoveCount: {}"_fmt(m_moveCount)).draw(24, Vec2{Scene::Width() - Scene::Width() / 3, 20});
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
