// Fill out your copyright notice in the Description page of Project Settings.


#include "Racer.h"
#include "Components/CapsuleComponent.h"
#include "GameFrameWork/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "PaperSpriteComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "Obstacle.h"
#include "Components/InputComponent.h"

ARacer::ARacer()
{
	PrimaryActorTick.bCanEverTick = false;
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	SetRootComponent(CapsuleComponent);
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	SpriteComponent = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("SpriteComponent"));
	SpriteComponent->SetupAttachment(RootComponent);
}

void ARacer::BeginPlay()
{
	Super::BeginPlay();
	CapsuleComponent->OnComponentBeginOverlap.AddDynamic(this, &ARacer::OnOverlapBegin);
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController && InputMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InputMappingContext, 0);
		}
	}
}

void ARacer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInputComponent && MoveAction)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ARacer::Move);
	}
}

void ARacer::Move(const FInputActionValue& Value)
{
	FVector2D moveValue = Value.Get<FVector2D>();
	if(CanMove && abs(moveValue.Y) > 0.f)
	{
		float DeltaTime = GetWorld()->GetDeltaSeconds();
		float RotationAngle = moveValue.X * TurnSpeed * DeltaTime;
		AddActorLocalRotation(FRotator(-RotationAngle, 0.f, 0.f));
		FVector CurrentLocation = GetActorLocation();
		float EffectiveMoveSpeed = MoveSpeed;
		if (moveValue.Y < 0.f)
		{
			EffectiveMoveSpeed *= 0.5f;
		}
		FVector DistanceToMove = GetActorUpVector() * moveValue.Y * EffectiveMoveSpeed * DeltaTime;
		SetActorLocation(CurrentLocation + DistanceToMove);
	}
}

void ARacer::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
							UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
							const FHitResult& SweepResult)
{
	AObstacle* obstacle = Cast<AObstacle>(OtherActor);
	if (obstacle)
		CanMove = false;
}
