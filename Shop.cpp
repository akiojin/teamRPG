#include "Shop.h"

#include "PlayerFactory.h"

#include <algorithm>

namespace Tower
{
    namespace
    {
        // コスト帯別出現率（%）。行 = 階層1〜10、列 = 1〜5コスト
        const int ShopOdds[MaxFloor][CostTierCount] =
        {
            { 100,  0,  0,  0,  0 }, // 1階層
            { 100,  0,  0,  0,  0 }, // 2階層
            {  75, 25,  0,  0,  0 }, // 3階層
            {  55, 30, 15,  0,  0 }, // 4階層
            {  45, 33, 20,  2,  0 }, // 5階層
            {  30, 40, 25,  5,  0 }, // 6階層
            {  20, 32, 35, 12,  1 }, // 7階層
            {  15, 22, 35, 25,  3 }, // 8階層
            {  10, 15, 30, 33, 12 }, // 9階層
            {   5, 10, 20, 40, 25 }, // 10階層
        };

        // 1種あたりのプール枚数。index 0 = 1コスト
        const int UnitCopies[CostTierCount] = { 30, 25, 18, 12, 9 };

        bool IsValidCost(int cost)
        {
            return cost >= 1 && cost <= CostTierCount;
        }

        int ClampFloor(int floor)
        {
            return std::max(1, std::min(floor, MaxFloor));
        }
    }

    // ============================================================
    // UnitPool
    // ============================================================

    UnitPool UnitPool::FromPlayerFactory()
    {
        UnitPool pool;
        for (const PlayerData& data : PlayerFactory::GetDataList())
        {
            // ID 0 は未登録キャラを生成するときに使う予備データ。
            if (data.id != 0)
            {
                pool.RegisterUnit(data.id, data.cost);
            }
        }
        return pool;
    }

    int UnitPool::CopiesPerUnit(int cost)
    {
        return IsValidCost(cost) ? UnitCopies[cost - 1] : 0;
    }

    bool UnitPool::RegisterUnit(UnitId id, int cost)
    {
        if (id == NoUnit || !IsValidCost(cost)) return false;
        if (m_entries.count(id) != 0) return false;

        const int copies = CopiesPerUnit(cost);
        m_entries.emplace(id, Entry{ cost, copies, copies });
        m_tiers[cost - 1].push_back(id);
        return true;
    }

    int UnitPool::GetCost(UnitId id) const
    {
        auto it = m_entries.find(id);
        return it != m_entries.end() ? it->second.cost : 0;
    }

    int UnitPool::GetRemaining(UnitId id) const
    {
        auto it = m_entries.find(id);
        return it != m_entries.end() ? it->second.remaining : 0;
    }

    int UnitPool::GetRemainingInTier(int cost) const
    {
        if (!IsValidCost(cost)) return 0;

        int total = 0;
        for (UnitId id : m_tiers[cost - 1])
        {
            total += m_entries.at(id).remaining;
        }
        return total;
    }

    bool UnitPool::Take(UnitId id, int count)
    {
        auto it = m_entries.find(id);
        if (it == m_entries.end() || count <= 0) return false;
        if (it->second.remaining < count) return false;

        it->second.remaining -= count;
        return true;
    }

    void UnitPool::Return(UnitId id, int count)
    {
        auto it = m_entries.find(id);
        if (it == m_entries.end() || count <= 0) return;

        Entry& e = it->second;
        e.remaining = std::min(e.remaining + count, e.maxCopies);
    }

    UnitId UnitPool::Pick(int cost, std::mt19937& rng) const
    {
        const int total = GetRemainingInTier(cost);
        if (total <= 0) return NoUnit;

        std::uniform_int_distribution<int> dist(0, total - 1);
        int roll = dist(rng);

        for (UnitId id : m_tiers[cost - 1])
        {
            const int remaining = m_entries.at(id).remaining;
            if (roll < remaining) return id;
            roll -= remaining;
        }
        return NoUnit; // ここには来ない
    }

    // ============================================================
    // Shop
    // ============================================================

    Shop::Shop(UnitPool& pool, std::uint32_t seed)
        : m_pool(pool)
        , m_rng(seed)
    {
        m_slots.fill(NoUnit);
    }

    Shop::~Shop()
    {
        ReturnSlotsToPool();
    }

    void Shop::Open(int clearedFloor)
    {
        // これから挑む階層の出現率に切り替える（最上階より上には行かない）
        m_oddsFloor = ClampFloor(clearedFloor + 1);

        if (m_locked) return;
        Refresh();
    }

    ShopResult Shop::Reroll(int& gold)
    {
        if (gold < RerollCost) return ShopResult::NotEnoughGold;

        gold -= RerollCost;
        Refresh();
        return ShopResult::Success;
    }

    ShopResult Shop::Buy(int slot, int& gold, const CanReceiveFunc& canReceive, UnitId* outUnit)
    {
        if (slot < 0 || slot >= ShopSlotCount) return ShopResult::InvalidSlot;

        const UnitId id = m_slots[slot];
        if (id == NoUnit) return ShopResult::EmptySlot;

        const int cost = m_pool.GetCost(id);
        if (gold < cost) return ShopResult::NotEnoughGold;
        if (canReceive && !canReceive(id)) return ShopResult::CannotReceive;

        // ショップに並べた時点でプールから取り出し済みなので、ここではプールを触らない
        gold -= cost;
        m_slots[slot] = NoUnit;
        if (outUnit) *outUnit = id;
        return ShopResult::Success;
    }

    int Shop::Sell(UnitId id, int star, int& gold)
    {
        const int cost = m_pool.GetCost(id);
        const int copies = GetCopiesForStar(star);
        if (cost == 0 || copies == 0) return 0;

        const int price = GetSellPrice(cost, star);
        gold += price;
        m_pool.Return(id, copies);
        return price;
    }

    void Shop::ReleaseAll()
    {
        ReturnSlotsToPool();
    }

    int Shop::GetSlotPrice(int slot) const
    {
        if (slot < 0 || slot >= ShopSlotCount) return 0;
        return m_pool.GetCost(m_slots[slot]);
    }

    std::array<int, CostTierCount> Shop::GetOdds(int floor)
    {
        const int f = ClampFloor(floor);
        std::array<int, CostTierCount> odds{};
        for (int i = 0; i < CostTierCount; ++i)
        {
            odds[i] = ShopOdds[f - 1][i];
        }
        return odds;
    }

    int Shop::GetCopiesForStar(int star)
    {
        switch (star)
        {
        case 1: return 1;
        case 2: return 3;
        case 3: return 9;
        default: return 0;
        }
    }

    int Shop::GetSellPrice(int cost, int star)
    {
        const int copies = GetCopiesForStar(star);
        if (!IsValidCost(cost) || copies == 0) return 0;

        const int total = cost * copies;     // 合成に使った総額
        if (star == 1 || cost == 1) return total;
        return total - 1;
    }

    void Shop::Refresh()
    {
        // 並んでいた（未購入の）キャラをプールへ戻してから引き直す
        ReturnSlotsToPool();

        for (UnitId& slot : m_slots)
        {
            const int tier = RollCostTier();

            // 選ばれた帯が空なら一つ下の帯に落とす
            for (int cost = tier; cost >= 1; --cost)
            {
                const UnitId id = m_pool.Pick(cost, m_rng);
                if (id != NoUnit && m_pool.Take(id))
                {
                    slot = id;
                    break;
                }
            }
        }
    }

    void Shop::ReturnSlotsToPool()
    {
        for (UnitId& slot : m_slots)
        {
            if (slot != NoUnit)
            {
                m_pool.Return(slot);
                slot = NoUnit;
            }
        }
    }

    int Shop::RollCostTier()
    {
        const int f = m_oddsFloor;
        std::uniform_int_distribution<int> dist(1, 100);
        int roll = dist(m_rng);

        for (int i = 0; i < CostTierCount; ++i)
        {
            roll -= ShopOdds[f - 1][i];
            if (roll <= 0) return i + 1;
        }
        return 1; // 表の合計が100未満だった場合の保険
    }
}
