#include "MenuGameMode.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

AMenuGameMode::AMenuGameMode()
{
	DefaultPawnClass = nullptr;   // the title screen has no character
}

void AMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (!PC || !MenuWidgetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("MenuGameMode: missing player controller or MenuWidgetClass"));
		return;
	}
	if (UUserWidget* Menu = CreateWidget<UUserWidget>(PC, MenuWidgetClass)) Menu->AddToViewport();
	PC->SetInputMode(FInputModeUIOnly());
	PC->bShowMouseCursor = true;
}