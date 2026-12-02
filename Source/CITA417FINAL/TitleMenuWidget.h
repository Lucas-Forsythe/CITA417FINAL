#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TitleMenuWidget.generated.h"

class UButton;

UCLASS()
class CITA417FINAL_API UTitleMenuWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> StartButton;
	UPROPERTY(meta=(BindWidget)) TObjectPtr<UButton> QuitButton;
	UPROPERTY(EditAnywhere, Category="Menu") FName ArenaLevelName = TEXT("L_Arena");

	UFUNCTION() void OnStartClicked();
	UFUNCTION() void OnQuitClicked();
};