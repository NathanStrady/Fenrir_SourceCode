// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/PC_Fenrir.h"

#include "EnhancedInputSubsystems.h"

class UEnhancedInputLocalPlayerSubsystem;

void APC_Fenrir::BeginPlay()
{
	Super::BeginPlay();
}

void APC_Fenrir::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
		}
	}
}
