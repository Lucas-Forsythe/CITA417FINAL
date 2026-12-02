#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MenuGameMode.generated.h"

class UUserWidget;

UCLASS()
class CITA417FINAL_API AMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMenuGameMode();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category="Menu") TSubclassOf<UUserWidget> MenuWidgetClass;
};