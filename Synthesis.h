#pragma once

#include <string>
#include <vector>

#include "Bench.h"
#include "Party.h"

// 合成（Issue #21）。
// 同じキャラ・同じ星が3体そろうと、1体が星+1になって残りの2体は消える。
// 星2は星1×3、星3は星2×3（星1換算で9体）。星3が上限。
// 出撃中のキャラを優先して残すので、場のキャラの星がその場で上がる。
class Synthesis
{
public:
    // 合成できる組み合わせがなくなるまで繰り返し合成する。
    // 戻り値は合成が起きた回数。messages には表示用のログが入る。
    static int TrySynthesize(Party& party, Bench& bench,
                             std::vector<std::string>& messages);

    // id の星1があと1体で合成できる状態か（ベンチ満員でも買える判定用）。
    static bool CanSynthesizeWith(const Party& party, const Bench& bench, int id);
};
