#include "GameClear.h"

GameClear::GameClear(const InitData& init) :
	IScene(init), m_isGameClear(false) {
	
}

void GameClear::updateGameClear() {
	m_isGameClear = true;

	//ボタンの更新m
	m_titleTransition.update(m_titleButton.mouseOver());

	if (m_titleButton.leftClicked()) {
		changeScene(SceneState::Title, 1.0s);
	}
}

//ゲームクリア後に描画する
void GameClear::DrawGameClear() const {
	if (!m_isGameClear) return;
	m_blackTranspairentImage.draw(ColorF(0.0, 0.5));

	m_clearFont(U"GameClear").drawAt(80, Vec2{ Scene::Width() / 2,Scene::Height() / 4 });

	m_titleButton.draw(ColorF{ 1.0, 1.5 - m_titleTransition.value()}).drawFrame(2);

	boldFont(U"Title").drawAt(36, m_titleButton.center(), ColorF{ 0.1 });
}
