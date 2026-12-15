#include "Angels.h"
#include <algorithm>
namespace {
using T = EffectType;
void Add(ActionResult& r, T type, int id, int value) { r.effects.push_back({type,id,value}); }
void All(ActionResult& r, const std::vector<TargetInfo>& ts, T type, int value) { for (auto& t : ts) Add(r,type,t.id,value); }
int Weak(const std::vector<TargetInfo>& ts) { return std::min_element(ts.begin(),ts.end(),[](auto& a,auto& b){return a.hp<b.hp;})->id; }
}
Matriel::Matriel():Enemy(0,"マトリエル",100,10){}
std::string Matriel::GetIntent() const { return Cycle(2)==0?"溶解液：全体攻撃・腐食+1":"単体攻撃"; }
ActionResult Matriel::OnAct(const std::vector<TargetInfo>& ts){ ActionResult r{GetIntent(),{}}; if(Cycle(2)==0){All(r,ts,T::Damage,8);All(r,ts,T::Corrosion,1);}else Add(r,T::Damage,ts.front().id,14);return r; }
Shamshel::Shamshel():Enemy(1,"シャムシエル",145,20){}
std::string Shamshel::GetIntent() const { return std::vector<std::string>{"光の鞭：2連撃","捕縛：耐久30","捕縛対象へ集中攻撃","捕縛解除"}[Cycle(4)]; }
ActionResult Shamshel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};int id=ts.front().id;switch(Cycle(4)){case 0:Add(r,T::Damage,id,10);Add(r,T::Damage,id,10);break;case 1:Add(r,T::Bind,id,30);break;case 2:for(auto& t:ts)if(t.bind>0)Add(r,T::Damage,t.id,45);if(r.effects.empty())r.message="捕縛解除により集中攻撃失敗";break;case 3:All(r,ts,T::ReleaseBind,0);break;}return r;}
Sachiel::Sachiel():Enemy(2,"サキエル",180,30){}
std::string Sachiel::GetIntent() const {return std::vector<std::string>{"通常攻撃","光の槍を充填","光の槍：大ダメージ","自己再生"}[Cycle(4)];}
ActionResult Sachiel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};switch(Cycle(4)){case 0:Add(r,T::Damage,ts.front().id,16);break;case 2:Add(r,T::Damage,ts.front().id,48);break;case 3:Heal(12);break;}return r;}
Israfel::Israfel():Enemy(3,"イスラフェル",240,30){}
std::string Israfel::GetIntent() const{return split_?"分裂体攻撃：片方だけ撃破すると再生":"通常攻撃：HP半分以下で分裂";}
std::string Israfel::GetStatus() const{return split_?name_+" 甲HP:"+std::to_string(a_)+"/65 乙HP:"+std::to_string(b_)+"/65":Enemy::GetStatus();}
HitResult Israfel::TakeDamage(int damage,HitPart part){if(IsDead())return {};if(!split_){auto r=Enemy::TakeDamage(damage,part);if(part==HitPart::Body&&Below(50)){split_=true;a_=b_=65;hp_=130;field_=0;r.message="甲・乙に分裂！";}return r;}if(part==HitPart::Body)return {0,0,"甲または乙を選択してください"};int& p=part==HitPart::Alpha?a_:b_;int d=std::min(p,std::max(0,damage));p-=d;hp_=a_+b_;return {0,d,"分裂体に攻撃"};}
ActionResult Israfel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};if(!split_)Add(r,T::Damage,ts.front().id,18);else{if(!a_){a_=35;r.message+=" / 甲再生";}if(!b_){b_=35;r.message+=" / 乙再生";}hp_=a_+b_;Add(r,T::Damage,ts.front().id,12);Add(r,T::Damage,ts.back().id,12);}return r;}
Bardiel::Bardiel():Enemy(4,"バルディエル",280,40){}
std::string Bardiel::GetIntent() const{return Cycle(4)==0?"侵食開始：侵食率20%付与":"通常攻撃・既存侵食+20%";}
ActionResult Bardiel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};if(Cycle(4)==0){auto it=std::find_if(ts.begin(),ts.end(),[](auto& t){return t.infection==0;});if(it!=ts.end())Add(r,T::Infection,it->id,20);else Add(r,T::Damage,ts.front().id,20);}else Add(r,T::Damage,ts.front().id,22);for(auto& t:ts)if(t.infection>0&&t.infection<100)Add(r,T::Infection,t.id,20);return r;}
Ramiel::Ramiel():Enemy(5,"ラミエル",320,100){}
std::string Ramiel::GetIntent() const{return std::vector<std::string>{"ATフィールド再展開","加粒子砲まで残り2ターン","加粒子砲まで残り1ターン","加粒子砲：AT破壊で阻止可能","フィールド弱体化"}[Cycle(5)];}
ActionResult Ramiel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};switch(Cycle(5)){case 0:SetField(maxField_);break;case 3:if(field_>0)All(r,ts,T::Damage,85);else r.message="AT破壊により発射阻止！";break;case 4:SetField(0);break;}return r;}
Leliel::Leliel():Enemy(6,"レリエル",350,40){}
std::string Leliel::GetIntent() const{return Cycle(4)==0?"虚数空間への取り込み（単独時は攻撃）":"通常攻撃";}
ActionResult Leliel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};auto it=std::find_if(ts.begin(),ts.end(),[](auto& t){return t.trapped==0;});int free=0;for(auto& t:ts)if(!t.trapped&&t.infection<100)++free;if(Cycle(4)==0&&free>1&&it!=ts.end())Add(r,T::Trap,it->id,3);else Add(r,T::Damage,ts.front().id,28);return r;}
Sahaquiel::Sahaquiel():Enemy(7,"サハクィエル",400,30){}
std::string Sahaquiel::GetIntent() const{return Cycle(5)==4?"落下衝撃：全体大ダメージ":"落下まで残り"+std::to_string(5-Cycle(5))+"ターン（今ターン終了で1減少）";}
ActionResult Sahaquiel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};if(Cycle(5)==4)All(r,ts,T::Damage,110);return r;}
Armisael::Armisael():Enemy(8,"アルミサエル",460,60){}
std::string Armisael::GetIntent() const{return Below(30)?"第3形態：全体攻撃・侵食+20%":Below(70)?"第2形態：融合・HP吸収・侵食+25%":"第1形態：AT強化・単体攻撃";}
ActionResult Armisael::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};drainTarget_=-1;int id=ts.front().id;if(Below(30)){All(r,ts,T::Damage,32);All(r,ts,T::Infection,20);}else if(Below(70)){drainTarget_=id;Add(r,T::Damage,id,30);Add(r,T::Infection,id,25);}else{SetField(field_+10);Add(r,T::Damage,id,24);}return r;}
void Armisael::NotifyDamageDealt(int id,int damage){if(!IsDead()&&drainTarget_>=0&&id==drainTarget_){Heal(damage);drainTarget_=-1;}}
Zeruel::Zeruel():Enemy(9,"ゼルエル",550,90){}
std::string Zeruel::GetIntent() const{return Below(30)?"猛攻：全体攻撃＋弱った機体へ集中攻撃":std::vector<std::string>{"腕の2連撃","ATフィールド強化","全体光線","最低HPの機体へ強打"}[Cycle(4)];}
ActionResult Zeruel::OnAct(const std::vector<TargetInfo>& ts){ActionResult r{GetIntent(),{}};if(Below(30)){All(r,ts,T::Damage,35);Add(r,T::Damage,Weak(ts),50);}else switch(Cycle(4)){case 0:Add(r,T::Damage,ts.front().id,25);Add(r,T::Damage,ts.front().id,25);break;case 1:SetField(maxField_);break;case 2:All(r,ts,T::Damage,45);break;case 3:Add(r,T::Damage,Weak(ts),60);break;}return r;}
