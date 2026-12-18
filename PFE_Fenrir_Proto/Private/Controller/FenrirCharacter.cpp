// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/FenrirCharacter.h"

#include "EnhancedInputComponent.h"
#include "PFE_Fenrir_Proto.h"
#include "Camera/CameraComponent.h"
#include "Controller/FenrirMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

AFenrirCharacter::AFenrirCharacter(const FObjectInitializer& ObjectInitializer) :
	Super(ObjectInitializer.SetDefaultSubobjectClass<UFenrirMovementComponent>(ACharacter::CharacterMovementComponentName))
{
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
	
	UFenrirMovementComponent* fc = Cast<UFenrirMovementComponent>(GetCharacterMovement());
	
	if (fc)
	{
		fc->bOrientRotationToMovement = true;
		fc->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
		fc->JumpZVelocity = 500.f;
		fc->AirControl = 0.35f;
		fc->MaxWalkSpeed = 500.f;
		fc->MinAnalogWalkSpeed = 20.f;
		fc->BrakingDecelerationWalking = 2000.f;
		fc->BrakingDecelerationFalling = 1500.0f;
		fc->BrakingDecelerationWallRun = 1000.f;
	}
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);
	FollowCamera->bUsePawnControlRotation = false;
}

// Called when the game starts or when spawned
void AFenrirCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AFenrirCharacter::HandleMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		if (GetFenrirMovementComponent()->IsWallRunning())
		{
			if (Forward > 0)
			{
				AddMovementInput(GetActorForwardVector(), Forward);
			}
			return; 
		}
		
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void AFenrirCharacter::HandleLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AFenrirCharacter::HandleJumpStart()
{
	Jump();
}

void AFenrirCharacter::HandleJumpEnd()
{
	StopJumping();
}

UFenrirMovementComponent* AFenrirCharacter::GetFenrirMovementComponent() const
{
	return Cast<UFenrirMovementComponent>(GetCharacterMovement());
}

// Called every frame
void AFenrirCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AFenrirCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AFenrirCharacter::JumpPressed);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AFenrirCharacter::JumpReleased);
		
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFenrirCharacter::MoveInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AFenrirCharacter::LookInput);
		
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFenrirCharacter::LookInput);
	}
	else
	{
		UE_LOG(LogPFE_Fenrir_Proto, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void AFenrirCharacter::MoveInput(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	HandleMove(MovementVector.X, MovementVector.Y);
}

void AFenrirCharacter::LookInput(const FInputActionValue& Value)
{
	const FVector2D LookAxisVector = Value.Get<FVector2D>();
	HandleLook(LookAxisVector.X, LookAxisVector.Y);
}

void AFenrirCharacter::JumpPressed()
{
	if (GetFenrirMovementComponent()->IsWallRunning())
	{
		GetFenrirMovementComponent()->SetWallJump(true);
	} else
	{
		HandleJumpStart();
	}
}

void AFenrirCharacter::JumpReleased()
{
	HandleJumpEnd();
}







