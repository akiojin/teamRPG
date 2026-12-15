#include "Item.h"

#include "ExpMoneyData.h"
#include "Player.h"

#include <array>
#include <utility>

// ------------------------------------------------------------
// アイテムのデータ表
// 数値はすべて仮の値。バランス調整はここを書き換えるだけでいい。
// 並び順は enum_item の順番（ITEM_HP_POTION から）と一致させる。
// ------------------------------------------------------------
namespace
{
    const std::array<Item, ITEM_COUNT> kItemTable = {
        Item(ITEM_HP_POTION, "HP回復薬", ItemEffectType::HealHp, 50),
        Item(ITEM_MP_POTION, "MP回復薬", ItemEffectType::HealMp, 30),
        Item(ITEM_MONEY_BAG, "お金袋", ItemEffectType::AddMoney, 10),
    };

    const Item kNoneItem(ITEM_NONE, "", ItemEffectType::None, 0);
}

Item::Item(enum_item id, std::string name, ItemEffectType effectType, int effectValue)
    : mId(id)
    , mName(std::move(name))
    , mEffectType(effectType)
    , mEffectValue(effectValue)
{
}

const Item& Item::GetData(enum_item item)
{
    if (!IsValid(item))
    {
        return kNoneItem;
    }
    return kItemTable[static_cast<size_t>(item)];
}

bool Item::IsValid(enum_item item)
{
    return item >= 0 && item < ITEM_COUNT;
}

// ------------------------------------------------------------
// 所持状態
// ------------------------------------------------------------
int* ItemBag::NumPtr(enum_item item)
{
    switch (item)
    {
    case ITEM_HP_POTION: return &hp_potion_num;
    case ITEM_MP_POTION: return &mp_potion_num;
    case ITEM_MONEY_BAG: return &money_bag_num;
    default:             return nullptr;
    }
}

const int* ItemBag::NumPtr(enum_item item) const
{
    switch (item)
    {
    case ITEM_HP_POTION: return &hp_potion_num;
    case ITEM_MP_POTION: return &mp_potion_num;
    case ITEM_MONEY_BAG: return &money_bag_num;
    default:             return nullptr;
    }
}

int ItemBag::GetItemCount(enum_item item) const
{
    const int* num = NumPtr(item);
    if (num == nullptr)
    {
        return -1;
    }
    return *num;
}

void ItemBag::Reset()
{
    hp_potion_num = 0;
    mp_potion_num = 0;
    money_bag_num = 0;
}

// ------------------------------------------------------------
// 獲得処理
// ------------------------------------------------------------
void ItemBag::Get_Item(enum_item item, int count)
{
    if (count <= 0)
    {
        return;
    }

    int* num = NumPtr(item);
    if (num == nullptr)
    {
        return;
    }

    *num += count;
}

// ------------------------------------------------------------
// 使用処理
// ------------------------------------------------------------
bool ItemBag::Use_Item(enum_item item, Player& target, ExpMoneyData& money)
{
    int* num = NumPtr(item);
    if (num == nullptr || *num < 1)
    {
        return false; // 手持ちにないので使えない
    }

    // 効果が無駄になる状態では消費しない。
    switch (Item::GetData(item).GetEffectType())
    {
    case ItemEffectType::HealHp:
        if (target.IsDead() || target.GetHp() >= target.GetMaxHp())
        {
            return false;
        }
        break;
    case ItemEffectType::HealMp:
        if (target.IsDead() || target.GetMp() >= target.GetMaxMp())
        {
            return false;
        }
        break;
    default:
        break;
    }

    *num -= 1;
    return Effect_Item(item, target, money);
}

// ------------------------------------------------------------
// 効果処理
// ------------------------------------------------------------
bool ItemBag::Effect_Item(enum_item item, Player& target, ExpMoneyData& money)
{
    switch (item)
    {
    case ITEM_HP_POTION: return Effect_HpPotion(target);
    case ITEM_MP_POTION: return Effect_MpPotion(target);
    case ITEM_MONEY_BAG: return Effect_MoneyBag(money);
    default:             return false;
    }
}

bool ItemBag::Effect_HpPotion(Player& target)
{
    const int value = Item::GetData(ITEM_HP_POTION).GetEffectValue();
    return target.HealHp(value) > 0;
}

bool ItemBag::Effect_MpPotion(Player& target)
{
    const int value = Item::GetData(ITEM_MP_POTION).GetEffectValue();
    return target.HealMp(value) > 0;
}

bool ItemBag::Effect_MoneyBag(ExpMoneyData& money)
{
    const int value = Item::GetData(ITEM_MONEY_BAG).GetEffectValue();
    return money.AddMoney(value);
}

// ------------------------------------------------------------
// ボスドロップ
// ------------------------------------------------------------
enum_item DecideDropItem(int floor, std::mt19937& rng)
{
    // 階層は1〜10に丸める（タワーの階層数）。
    if (floor < 1)
    {
        floor = 1;
    }
    if (floor > 10)
    {
        floor = 10;
    }

    // 出現の重み（仮の値）。深い階層ほどお金袋が出やすくなる。
    const int hpWeight = 50;
    const int mpWeight = 30;
    const int moneyWeight = 10 + floor * 2; // 1階:12 〜 10階:30
    const int total = hpWeight + mpWeight + moneyWeight;

    std::uniform_int_distribution<int> dist(0, total - 1);
    const int roll = dist(rng);

    if (roll < hpWeight)
    {
        return ITEM_HP_POTION;
    }
    if (roll < hpWeight + mpWeight)
    {
        return ITEM_MP_POTION;
    }
    return ITEM_MONEY_BAG;
}

enum_item ItemBag::GetBossDrop(int floor, std::mt19937& rng)
{
    const enum_item drop = DecideDropItem(floor, rng);
    Get_Item(drop);
    return drop;
}
