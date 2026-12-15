#pragma once
#include "Enemy.h"
class Matriel final : public Enemy {
public:
    Matriel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Shamshel final : public Enemy {
public:
    Shamshel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Sachiel final : public Enemy {
public:
    Sachiel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Israfel final : public Enemy {
public:
    Israfel();
    std::string GetIntent() const override;
    HitResult TakeDamage(int damage, HitPart part = HitPart::Body) override;
    std::string GetStatus() const override;
    bool IsSplit() const { return split_; }
    int GetAlphaHP() const { return a_; }
    int GetBetaHP() const { return b_; }
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
    bool split_ = false;
    int a_ = 0, b_ = 0;
};
class Bardiel final : public Enemy {
public:
    Bardiel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Ramiel final : public Enemy {
public:
    Ramiel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Leliel final : public Enemy {
public:
    Leliel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Sahaquiel final : public Enemy {
public:
    Sahaquiel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};
class Armisael final : public Enemy {
public:
    Armisael();
    std::string GetIntent() const override;
    void NotifyDamageDealt(int targetId, int actualDamage) override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
    int drainTarget_ = -1;
};
class Zeruel final : public Enemy {
public:
    Zeruel();
    std::string GetIntent() const override;
private:
    ActionResult OnAct(const std::vector<TargetInfo>& targets) override;
};

