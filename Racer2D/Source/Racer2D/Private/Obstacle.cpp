// Fill out your copyright notice in the Description page of Project Settings.


#include "Obstacle.h"
#include "Components/CapsuleComponent.h"
#include "PaperSpriteComponent.h"

AObstacle::AObstacle()
{
	PrimaryActorTick.bCanEverTick = false;
    CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
    SetRootComponent(CapsuleComponent);
    SpriteComponent = CreateDefaultSubobject<UPaperSpriteComponent>(TEXT("SpriteComponent"));
    SpriteComponent->SetupAttachment(RootComponent);
}

void AObstacle::BeginPlay()
{
	Super::BeginPlay();
}

