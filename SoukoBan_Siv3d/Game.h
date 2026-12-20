# pragma once
# include <memory>
# include "Common.h"
# include "Map.h"
# include "Player.h"
# include "Block.h"
# include "GameClear.h"

//ゲームシーン
class Game : public App::Scene {
public:

	Game(const InitData& init);

	void update() override;

	void draw() const override;

	bool CheckClear(Array<Block>& blocks) const;

	void Reset();

	void DrawResetButton() const;

	void MoveCount();

	void DrawMoveCount() const;

	void DrawMinMove() const;

private:

	std::unique_ptr<Map> map = std::make_unique<Map>();//インスタンスを安全に生成
	Grid<int32> csvPath = map->LoadCSV(U"example/map.csv");
	Rect blackTranspairentImage;

	std::unique_ptr<Player> player = std::make_unique<Player>(map->Get_Player_Start().x, map->Get_Player_Start().y);//プレイヤー生成
	Array<Block> blocks;//ブロック（配列）生成

	GameClear gameClear;

	RoundRect m_ResetButton{ Vec2{ 20, 500 },100, 50, 8  };

	Transition m_ResetTransition{0.3s, 0.1s};

	const Font& boldFont = FontAsset(U"Bold");

	const int32 m_minMove = 9;
	int32 m_moveCount;

	//BGM読み込み
	const Audio gameBGM{ U"example/Audio/BGM/447_BPM100.mp3", Loop::Yes };

};

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
