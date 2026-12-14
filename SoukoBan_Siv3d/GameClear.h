#pragma once
#include "Common.h"
#include "Game.h"

class GameClear : public App::Scene {
public:

	GameClear(const InitData& init);

	void updateGameClear();

	void DrawGameClear() const;

private:

	const Rect m_blackTranspairentImage{ 0, 0, Scene::Width(), Scene::Height() };
	const Font m_clearFont{ FontMethod::MSDF, 48, Typeface::Medium };
	const Font m_scoreFont{ FontMethod::MSDF, 36, Typeface::Medium };

	RoundRect m_titleButton{Arg::center(Scene::Width() / 2, 300), 300, 60, 8};

	Transition m_titleTransition{ 0.2s, 0.1s };

	const Font& boldFont = FontAsset(U"Bold");

	bool m_isGameClear;
};
