#include "Synthesis.h"

#include <memory>

#include "Player.h"

namespace
{
constexpr int CopiesNeeded = 3; // 合成に必要な同じキャラ・同じ星の数
constexpr int MaxStar = 3;

// 候補1体分の場所。partyIndex / benchIndex のどちらか一方だけが有効。
struct Candidate
{
    std::shared_ptr<Player> player;
    bool inParty = false;
    std::size_t index = 0;
};

std::vector<Candidate> Collect(const Party& party, const Bench& bench, int id, int star)
{
    std::vector<Candidate> result;
    const auto& members = party.GetMembers();
    for (std::size_t i = 0; i < members.size(); ++i)
    {
        if (members[i] && members[i]->GetId() == id && members[i]->GetStar() == star)
        {
            result.push_back({members[i], true, i});
        }
    }
    const auto& benchMembers = bench.GetMembers();
    for (std::size_t i = 0; i < benchMembers.size(); ++i)
    {
        if (benchMembers[i] && benchMembers[i]->GetId() == id &&
            benchMembers[i]->GetStar() == star)
        {
            result.push_back({benchMembers[i], false, i});
        }
    }
    return result;
}
} // namespace

int Synthesis::TrySynthesize(Party& party, Bench& bench,
                             std::vector<std::string>& messages)
{
    int count = 0;
    bool changed = true;
    while (changed)
    {
        changed = false;
        // 星1から順に、合成できる組み合わせを探す。
        for (int star = 1; star < MaxStar && !changed; ++star)
        {
            // 候補に上がるキャラIDを集める（出撃中を先に見る）。
            std::vector<int> ids;
            for (const auto& member : party.GetMembers())
            {
                if (member && member->GetStar() == star)
                {
                    ids.push_back(member->GetId());
                }
            }
            for (const auto& member : bench.GetMembers())
            {
                if (member && member->GetStar() == star)
                {
                    ids.push_back(member->GetId());
                }
            }

            for (const int id : ids)
            {
                std::vector<Candidate> candidates = Collect(party, bench, id, star);
                if (candidates.size() < CopiesNeeded)
                {
                    continue;
                }

                // 先頭（出撃中がいれば出撃中）を残して星を上げ、残り2体を消す。
                Candidate keep = candidates[0];
                std::vector<Candidate> consume(candidates.begin() + 1,
                                               candidates.begin() + CopiesNeeded);
                // 消すときは番号がずれないよう、大きい番号から消す。
                for (int i = static_cast<int>(consume.size()) - 1; i >= 0; --i)
                {
                    if (consume[i].inParty)
                    {
                        party.RemoveMember(consume[i].index);
                    }
                    else
                    {
                        bench.Remove(consume[i].index);
                    }
                }
                keep.player->SetStar(star + 1);
                messages.push_back(keep.player->GetName() + " が ★" +
                                   std::to_string(star + 1) + " になった！");
                ++count;
                changed = true;
                break;
            }
        }
    }
    return count;
}

bool Synthesis::CanSynthesizeWith(const Party& party, const Bench& bench, int id)
{
    return Collect(party, bench, id, 1).size() == CopiesNeeded - 1;
}
