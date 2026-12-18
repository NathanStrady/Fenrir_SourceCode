// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/FenrirMovementComponent.h"

#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "Globals/FenrirEnum.h"
#include "Kismet/KismetSystemLibrary.h"

void UFenrirMovementComponent::PhysCustom(float deltaTime, int32 Iterations)
{
	switch (CustomMovementMode)
	{
	case CMOVE_Wall:
		if (WallSide == EFenrirWallSide::WALLSIDE_Right || WallSide == EFenrirWallSide::WALLSIDE_Left)
		{
			PhysWallRun(deltaTime, Iterations);
		} else if (WallSide == EFenrirWallSide::WALLSIDE_Front) {
			
		}
		break;
	default:
		break;
	}
	Super::PhysCustom(deltaTime, Iterations);
}

void UFenrirMovementComponent::OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
	if (PreviousMovementMode == MovementMode && PreviousCustomMode == CustomMovementMode)
	{
		Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);
		return;
	}

	#pragma region Leaving State Handlers
	if (PreviousMovementMode == EMovementMode::MOVE_Custom && PreviousCustomMode == EFenrirMovementMode::CMOVE_Wall)
	{
		GravityScale = 1.f;
		SetPlaneConstraintEnabled(false);
	}
	#pragma endregion

	#pragma region Entering State Handlers
	if (IsCustomMovementNode(CMOVE_Wall))
	{
		if (IsWallRunning())
		{
			SetPlaneConstraintEnabled(true);
			SetPlaneConstraintNormal(WallNormal);
			MaxCustomMovementSpeed = WallRunSpeed;
			GravityScale = WallRunGravityScale;
		} else
		{
			
		}
	}
	#pragma endregion
	Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);
}

void UFenrirMovementComponent::OnMovementUpdated(float DeltaSeconds, const FVector& OldLocation,
	const FVector& OldVelocity)
{
	switch (MovementMode)
	{
	case MOVE_Walking:
		break;
		
	case MOVE_Falling:
		if (CanWallSlide(WallSide))
		{
			SetMovementMode(MOVE_Custom, EFenrirMovementMode::CMOVE_Wall);
		}
		break;
	case MOVE_Flying:
		break;
	
	case MOVE_Custom:
		switch (CustomMovementMode)
		{
		case CMOVE_Wall:
			break;
		default:
			break;
		}
		break;
		
	default:
		break;
	}
}

bool UFenrirMovementComponent::IsFalling() const
{
	return (MovementMode == MOVE_Falling || IsCustomMovementNode(CMOVE_Wall))
		&& UpdatedComponent;
}

//TODO: Implement it
void UFenrirMovementComponent::PhysWallRun(float deltaTime, int32 Iterations)
{
	const FVector Position = FVector(CharacterOwner->GetActorLocation().X,
		CharacterOwner->GetActorLocation().Y,
		CharacterOwner->GetActorLocation().Z - 25.F);
	const FVector Right = CharacterOwner->GetActorRightVector();
	const FVector Left = -CharacterOwner->GetActorRightVector();
	
	AttachDirection = WallSide == WALLSIDE_Left ? Left : Right;
	const FRay WallRay(Position + (CharacterOwner->GetActorForwardVector() * -35.f), AttachDirection);
	const FVector End = WallRay.PointAt(WallDetectionRangeDuringWallRun);
	
	bool bWallHit = UKismetSystemLibrary::SphereTraceSingle(
	   GetWorld(),
	   WallRay.Origin,
	   End,
	   1.F,
	   UEngineTypes::ConvertToTraceType(ECC_Visibility), 
	   false,
	   ActorsToIgnore,
	   EDrawDebugTrace::ForDuration,
	   WallHit,
	   true,
	   FLinearColor::Green,
   FLinearColor::White,
   1
   );

	WallNormal = WallHit.Normal;
	if (!bWallHit)
	{
		SetMovementMode(MOVE_Falling);
		StartNewPhysics(deltaTime, Iterations);
		return; 
	}
	
	if (bWantToWallJump)
	{
		/* Better implementation needed */
		const FVector LaunchVelocity = FVector(WallNormal.X * WallRunJumpOffForce, WallNormal.Y * WallRunJumpOffForce, WallRunJumpHeight);
		CharacterOwner->LaunchCharacter(LaunchVelocity, false, true);

		SetIgnoreWallCheck(0.3f);
		SetMovementMode(MOVE_Falling);
		SetWallJump(false);
		StartNewPhysics(deltaTime, Iterations);
		return;
	}
	
	if (Velocity.Length() < 100.f)
	{
		SetIgnoreWallCheck(0.3f);
		SetMovementMode(MOVE_Falling);
		StartNewPhysics(deltaTime, Iterations);
		return;
	}
	
	FVector WallForward;
	if (WallSide == EFenrirWallSide::WALLSIDE_Right)
	{
		WallForward = FVector::CrossProduct(FVector::UpVector, WallNormal);
	}
	else
	{
		WallForward = FVector::CrossProduct(WallNormal, FVector::UpVector);
	}
	
	if (!WallForward.IsNearlyZero())
	{
		FRotator TargetRotation = WallForward.Rotation();
		CharacterOwner->SetActorRotation(TargetRotation);
	}

	AttachToSurface(AttachDirection, WallHit, deltaTime);
	Velocity = FVector::VectorPlaneProject(Velocity, WallNormal);
	PhysFalling(deltaTime, Iterations);

	#pragma region Wall Debug
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			3,
			15.0f,
			FColor::Red,
			FString::Printf(TEXT("Velocity Mag: %f"), Velocity.Length())
		);
		GEngine->AddOnScreenDebugMessage(
		4,
	15.0f,
		FColor::Red,
	FString::Printf(TEXT("Wall Distance Mag: %f"), WallDistance)
		);
	}
	#pragma endregion
}

void UFenrirMovementComponent::TickComponent(float DeltaTime, enum ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	#pragma region Debug States
	if(GEngine)
	{
		const UEnum* EnumPtr = StaticEnum<EMovementMode>();
		const UEnum* CustomEnumPtr = StaticEnum<EFenrirMovementMode>();
		FString ModeString = EnumPtr ? EnumPtr->GetNameStringByValue((int64)MovementMode.GetValue()) : TEXT("Unknown");
		FString CustomModeString = CustomEnumPtr ? CustomEnumPtr->GetNameStringByValue(CustomMovementMode) : TEXT("Unknown");
		GEngine->AddOnScreenDebugMessage(
			1,
			15.0f,
			FColor::White,
			FString::Printf(TEXT("Current States: %s"), *ModeString)
		);
		if (MovementMode == MOVE_Custom)
		{
			GEngine->AddOnScreenDebugMessage(
				2,
				15.0f,
				FColor::Red,
				FString::Printf(TEXT("Current Custom State: %s"), *CustomModeString)
			);
		}

	}
	#pragma endregion
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

float UFenrirMovementComponent::GetMaxSpeed() const
{
	switch (MovementMode)
	{
		case MOVE_Falling:
			return Velocity.Length();
		default:
			return Super::GetMaxSpeed();
	}

}

float UFenrirMovementComponent::GetMaxAcceleration() const
{
	return Super::GetMaxAcceleration();
}

float UFenrirMovementComponent::GetMaxBrakingDeceleration() const
{
	switch (MovementMode)
	{
		case MOVE_Custom:
			switch (CustomMovementMode)
			{
				case CMOVE_Wall:
					if (IsWallRunning())
					{
						return BrakingDecelerationWallRun;
					}
				default:
					return 0.F;
			}
		default:
			return Super::GetMaxBrakingDeceleration();
	}
}

void UFenrirMovementComponent::AttachToSurface(const FVector& Dir, const FHitResult& Hit, const float deltaTime)
{
	/*
	if (!UpdatedComponent) return;
	FVector NormalDir = Dir.GetSafeNormal();
	FVector CurrentPos = UpdatedComponent->GetComponentLocation();
	float WallOffset = CharacterOwner->GetCapsuleComponent()->GetScaledCapsuleRadius() + 1.f;
	FVector TargetPos = Hit.ImpactPoint + NormalDir * WallOffset;
	FVector NewPos = FMath::Lerp(CurrentPos, TargetPos, deltaTime * 10.F);
	UpdatedComponent->SetWorldLocation(TargetPos, false, nullptr, ETeleportType::None);
	*/
	
	/*
	FVector CurrentPos = UpdatedComponent->GetComponentLocation();
	const FVector Force = FVector::Distance(CurrentPos, Hit.Normal) * Hit.Normal;
	Velocity += Dir * force
	*/

	/*
	float x = Hit.Distance - WallDistance;
	float rayDirVel = FVector::DotProduct(Velocity, Dir);
	float springForce = (x * WallHoverForce) - (rayDirVel * WallHoverDamp);
	Velocity += Dir * springForce * deltaTime;
	*/
}

bool UFenrirMovementComponent::IsWallRunning() const
{
	return IsCustomMovementNode(CMOVE_Wall) &&
		(WallSide == EFenrirWallSide::WALLSIDE_Left || WallSide == WALLSIDE_Right);
}

bool UFenrirMovementComponent::IsCustomMovementNode(uint8 cm) const
{
	if (MovementMode == EMovementMode::MOVE_Custom && CustomMovementMode == cm)
		return true;
	return false;
}


// TODO: Ignore trigger zone
bool UFenrirMovementComponent::CanWallSlide(TEnumAsByte<EFenrirWallSide>& Side) const
{
	if (bIgnoreWallCheck)
	{
		return false;
	}
	
	FHitResult HitRight;
	FHitResult HitLeft;
	const FHitResult* ValidHit = nullptr;
	const FVector Position = FVector(CharacterOwner->GetActorLocation().X,
		CharacterOwner->GetActorLocation().Y,
		CharacterOwner->GetActorLocation().Z - 25.F);
	const FVector Right = CharacterOwner->GetActorRightVector();
	const FVector Left = -CharacterOwner->GetActorRightVector();

	
	const FVector StartLocation = Position;
	const FRay RightRay(StartLocation, Right);
	const FRay LeftRay(StartLocation, Left);

	const FVector EndRight = RightRay.PointAt(WallDetectionRange);
	const FVector EndLeft = LeftRay.PointAt(WallDetectionRange);

	bool bHitRight = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(),
		StartLocation,
		EndRight,
		UEngineTypes::ConvertToTraceType(ECC_Visibility), 
		false,
		ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		HitRight,
		true,
		FLinearColor::Green,
	FLinearColor::White,
	1
	);
	
	bool bHitLeft = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(),
		StartLocation,
		EndLeft,
		UEngineTypes::ConvertToTraceType(ECC_Visibility),
		false,
		ActorsToIgnore,
		EDrawDebugTrace::ForDuration,
		HitLeft,
		true,
		FLinearColor::Green,
		FLinearColor::White,
		1
	);

	if (!bHitRight && !bHitLeft) return false;
	
	if (bHitRight)
	{
		ValidHit = &HitRight;
		Side = WALLSIDE_Right;
	}
	else if (bHitLeft)
	{
		ValidHit = &HitLeft;
		Side = WALLSIDE_Left;
	}
	
	const float WallAngle = FMath::Abs(
	FVector::DotProduct(ValidHit->Normal, FVector::UpVector));
	
	return WallAngle < WallAngleTolerance;
}


bool UFenrirMovementComponent::CanAttemptJump() const
{
	return Super::CanAttemptJump();
}

void UFenrirMovementComponent::SetIgnoreWallCheck(float timer)
{
	bIgnoreWallCheck = true;
	GetWorld()->GetTimerManager().SetTimer(
		WallCheckTimerHandle,
		this,
		&UFenrirMovementComponent::ResetIgnoreWallCheck,
		timer,   
		false
	);
}

void UFenrirMovementComponent::ResetIgnoreWallCheck()
{
	bIgnoreWallCheck = false;
	GetWorld()->GetTimerManager().ClearTimer(WallCheckTimerHandle);
}


void UFenrirMovementComponent::SetWallRunning(bool wantToWallRun)
{
	if (bWantToWallRun != wantToWallRun)
		execSetWallRunning(wantToWallRun);
}

void UFenrirMovementComponent::SetWallJump(bool wantToWallJump)
{
	if (bWantToWallJump != wantToWallJump)
	{
		execSetWallJump(wantToWallJump);
	}
}


void UFenrirMovementComponent::execSetWallRunning(bool wantToWallRun)
{
	bWantToWallRun = wantToWallRun;
}

void UFenrirMovementComponent::execSetWallJump(bool wantToWallJump)
{
	bWantToWallJump = wantToWallJump;
}






