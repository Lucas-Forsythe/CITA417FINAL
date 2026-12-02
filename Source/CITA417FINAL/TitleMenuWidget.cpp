#include "TitleMenuWidget.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

void UTitleMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (StartButton) StartButton->OnClicked.AddDynamic(this, &UTitleMenuWidget::OnStartClicked);
	if (QuitButton) QuitButton->OnClicked.AddDynamic(this, &UTitleMenuWidget::OnQuitClicked);
}

void UTitleMenuWidget::OnStartClicked()
{
	UGameplayStatics::OpenLevel(this, ArenaLevelName);
}

void UTitleMenuWidget::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}