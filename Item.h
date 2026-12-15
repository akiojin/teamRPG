#pragma once

#include <random>
#include <string>

class Player;
class ExpMoneyData;

// アイテムの種類（Issue #12）。
// アイテムを増やすときは、ここ・ItemBag の「アイテム名_num」・
// Item.cpp のデータ表と Effect_Item の振り分けに同じ名前で追加する。
enum enum_item
{
    ITEM_NONE = -1,   // アイテムなし（ドロップなし等）
    ITEM_HP_POTION,   // HP回復薬
    ITEM_MP_POTION,   // MP回復薬
    ITEM_MONEY_BAG,   // お金袋

    ITEM_COUNT        // アイテム総数（必ず最後に置く）
};

// アイテムの効果の種類。
enum class ItemEffectType
{
    None,      // 効果なし
    HealHp,    // HPを回復する（値は回復量）
    HealMp,    // MPを回復する（値は回復量）
    AddMoney,  // 所持金を増やす（値は金額）
};

// アイテム1種類分のデータ（Issue #12）。
// ID・名前・効果（種類と値）を保持し、Getter で取得できる。
// 実際のデータ表は Item.cpp にあり、Item::GetData() で引く。
class Item
{
public:
    Item() = default;
    Item(enum_item id, std::string name, ItemEffectType effectType, int effectValue);

    enum_item GetId() const { return mId; }
    const std::string& GetName() const { return mName; }
    ItemEffectType GetEffectType() const { return mEffectType; }
    int GetEffectValue() const { return mEffectValue; }

    // アイテムIDからデータ表の1件を返す。
    // 不正なIDのときは ITEM_NONE のデータ（名前は空、効果なし）を返す。
    static const Item& GetData(enum_item item);

    // データ表に存在するアイテムかどうか。
    static bool IsValid(enum_item item);

private:
    enum_item mId = ITEM_NONE;
    std::string mName;
    ItemEffectType mEffectType = ItemEffectType::None;
    int mEffectValue = 0;
};

// 所持アイテムの状態と、獲得・使用の処理（Issue #12）。
//
// 所持数はアイテムごとの「アイテム名_num」で持つ。
//   0     = 手持ちにない
//   1以上 = 今持っている個数
//
// 使い方:
//   ItemBag bag;
//   bag.Get_Item(ITEM_HP_POTION);              // 獲得（個数が増える）
//   bag.Use_Item(ITEM_HP_POTION, player, money); // 使用（減って効果が発動）
//   enum_item drop = bag.GetBossDrop(floor, rng); // ボスドロップを決めて獲得
class ItemBag
{
public:
    ItemBag() = default;

    // 獲得処理。item に対応する「アイテム名_num」を count 個増やす。
    // 不正な item / count<=0 のときは何もしない。
    void Get_Item(enum_item item, int count = 1);

    // 使用処理。item に対応する「アイテム名_num」が1以上で、
    // 効果が意味のある状態（HP/MPが満タンでない等）のときに
    // 1つ減らして Effect_Item を呼び出す。
    // 戻り値: 使えたら true。持っていない・満タン等なら何もせず false。
    bool Use_Item(enum_item item, Player& target, ExpMoneyData& money);

    // ボスを倒したときのドロップを決めて、そのまま所持アイテムに追加する。
    // floor は倒した階層（1〜10。範囲外は端に丸める）。
    // 戻り値: ドロップしたアイテム。
    enum_item GetBossDrop(int floor, std::mt19937& rng);

    // item の所持数を返す（持っていなければ0、不正な item は -1）。
    int GetItemCount(enum_item item) const;

    // アイテムごとの所持数（表示用）。
    int GetHpPotionNum() const { return hp_potion_num; }
    int GetMpPotionNum() const { return mp_potion_num; }
    int GetMoneyBagNum() const { return money_bag_num; }

    // 全アイテムの所持数を0に戻す（ニューゲーム時など）。
    void Reset();

private:
    // 効果処理。item に対応する Effect_○○() を呼び出す。
    // 個数の増減はここでは行わない（増減は Get_Item / Use_Item の担当）。
    // 戻り値: 効果が実際に適用されたら true。
    bool Effect_Item(enum_item item, Player& target, ExpMoneyData& money);

    bool Effect_HpPotion(Player& target);
    bool Effect_MpPotion(Player& target);
    bool Effect_MoneyBag(ExpMoneyData& money);

    // enum_item に対応する「アイテム名_num」へのポインタ。
    // 対応付けはここ1か所に集約する。不正な item は nullptr。
    int* NumPtr(enum_item item);
    const int* NumPtr(enum_item item) const;

    int hp_potion_num = 0;   // HP回復薬の所持数
    int mp_potion_num = 0;   // MP回復薬の所持数
    int money_bag_num = 0;   // お金袋の所持数
};

// ボスを倒したときにドロップするアイテムを決める（獲得はしない）。
// 階層が深いほど、お金袋が出やすくなる（確率は仮の値。Item.cpp で調整できる）。
enum_item DecideDropItem(int floor, std::mt19937& rng);
