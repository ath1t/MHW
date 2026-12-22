#include "HuntGameMode.h"
#include "HunterCharacter.h"

AHuntGameMode::AHuntGameMode()
{
	DefaultPawnClass = AHunterCharacter::StaticClass();
}
