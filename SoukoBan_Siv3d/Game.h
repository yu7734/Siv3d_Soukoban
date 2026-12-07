# pragma once
# include <memory>
# include "Common.h"
# include "Map.h"
# include "Player.h"
# include "Block.h"

//ゲームシーン
class Game : public App::Scene {
public:

	Game(const InitData& init);

	void update() override;

	void draw() const override;

	void GameClear();

	void DrawGameClear() const;

	bool CheckClear(Array<Block>& blocks) const;

private:

	std::unique_ptr<Map> map = std::make_unique<Map>();//インスタンスを安全に生成
	Grid<int32> csvPath = map->LoadCSV(U"example/map.csv");
	Rect blackTranspairentImage;

	std::unique_ptr<Player> player = std::make_unique<Player>(map->Get_Player_Start().x, map->Get_Player_Start().y);//プレイヤー生成
	Array<Block> blocks;//ブロック（配列）生成

	const Font clearFont{ FontMethod::MSDF, 48, Typeface::Medium };

	bool isGameClear;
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
