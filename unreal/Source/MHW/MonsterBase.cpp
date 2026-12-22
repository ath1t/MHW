#include "MonsterBase.h"

AMonsterBase::AMonsterBase()
{
	PrimaryActorTick.bCanEverTick = false;
	Health = MaxHealth;
}

bool AMonsterBase::ApplyMonsterDamage(float Amount, FName Part)
{
	if (State == EMonsterState::Dead || State == EMonsterState::Captured)
	{
		return false;
	}
	Health = FMath::Max(0.f, Health - Amount);

	bool bBroke = false;
	if (!Part.IsNone() && !BrokenParts.Contains(Part))
	{
		float& Accum = PartDamage.FindOrAdd(Part);
		Accum += Amount;
		if (Accum >= PartBreakThreshold)
		{
			BrokenParts.Add(Part);
			bBroke = true;
		}
	}

	const float Fraction = MaxHealth > 0.f ? Health / MaxHealth : 0.f;
	if (Health <= 0.f) { State = EMonsterState::Dead; }
	else if (Fraction <= FleeHealthFraction) { State = EMonsterState::Fleeing; }
	else if (Fraction <= EnrageHealthFraction) { State = EMonsterState::Enraged; }
	else if (State == EMonsterState::Idle) { State = EMonsterState::Combat; }
	return bBroke;
}

bool AMonsterBase::TryCapture(int32 DrowsyVials, bool bSnared)
{
	// Sleeping: two vials. Awake: snare plus two vials. (Three.js rule.)
	const bool bCan = DrowsyVials >= 2 &&
		(State == EMonsterState::Sleeping || bSnared);
	if (bCan) { State = EMonsterState::Captured; }
	return bCan;
}
