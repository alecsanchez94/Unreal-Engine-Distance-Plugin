// Fill out your copyright notice in the Description page of Project Settings.


#include "DistanceTool.h"

#include "Components/SplineComponent.h"
#include "Components/TextRenderComponent.h"


// Sets default values
ADistanceTool::ADistanceTool()
{
	// Set this actor to call Tick() every frame. You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false; // Not needed for editor-only tool updates

	// Create and attach the Spline Component
	DistanceSpline = CreateDefaultSubobject<USplineComponent>(TEXT("DistanceSpline"));
	SetRootComponent(DistanceSpline); // Set the spline as the root component

	// Create and attach the Text Container Scene Component
	TextContainer = CreateDefaultSubobject<USceneComponent>(TEXT("TextContainer"));
	TextContainer->SetupAttachment(RootComponent); // Attach to the root (spline)

	// Set default unit
	DistanceUnits = EDistanceUnits::Meters;
}

// Called when the game starts or when spawned
void ADistanceTool::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADistanceTool::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Clear existing text components before regenerating
	ClearTextComponents();

	// Update segment texts
	UpdateSegmentTexts();

	// Update total distance text
	UpdateTotalText();
}

// Called every frame
void ADistanceTool::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

float ADistanceTool::ConvertDistanceToUnits(float DistanceCM, EDistanceUnits Units, FString& OutUnitString) const
{
	float ConvertedDistance = DistanceCM; // Default to centimeters

	switch (Units)
	{
	case EDistanceUnits::Centimeters:
		OutUnitString = TEXT(" cm");
		break;
	case EDistanceUnits::Meters:
		ConvertedDistance /= 100.0f;
		OutUnitString = TEXT(" m");
		break;
	case EDistanceUnits::Kilometers:
		ConvertedDistance /= 100000.0f;
		OutUnitString = TEXT(" km");
		break;
	case EDistanceUnits::Feet:
		ConvertedDistance /= 30.48f;
		OutUnitString = TEXT(" ft");
		break;
	case EDistanceUnits::Yards:
		ConvertedDistance /= 91.44f;
		OutUnitString = TEXT(" yd");
		break;
	case EDistanceUnits::Miles:
		ConvertedDistance /= 160934.0f;
		OutUnitString = TEXT(" mi");
		break;
	default:
		OutUnitString = TEXT(" cm"); // Fallback
		break;
	}

	return ConvertedDistance;
}

void ADistanceTool::ClearTextComponents()
{
	// Destroy all children of the TextContainer (which are our segment texts)
	for (UTextRenderComponent* SegmentText : SegmentDistanceTexts)
	{
		if (SegmentText && SegmentText->IsValidLowLevel())
		{
			// Destroy the segment text component
			SegmentText->DestroyComponent();
		}

	}
	

	// Clear the array of segment text references
	SegmentDistanceTexts.Empty();

	// Destroy the total distance text if it exists
	if (TotalDistanceText && TotalDistanceText->IsValidLowLevel())
	{
		TotalDistanceText->DestroyComponent();
		TotalDistanceText = nullptr; // Clear the reference
	}
}

void ADistanceTool::UpdateSegmentTexts()
{
	int32 NumSplinePoints = DistanceSpline->GetNumberOfSplinePoints();

	// Need at least 2 points for 1 segment
	if (NumSplinePoints < 2)
	{
		return;
	}

	for (int32 i = 0; i < NumSplinePoints - 1; ++i)
	{
		FVector StartLocation = DistanceSpline->GetLocationAtSplinePoint(i, ESplineCoordinateSpace::World);
		FVector EndLocation = DistanceSpline->GetLocationAtSplinePoint(i + 1, ESplineCoordinateSpace::World);

		float SegmentLengthCM = FVector::Dist(StartLocation, EndLocation);

		FString UnitString;
		float ConvertedDistance = ConvertDistanceToUnits(SegmentLengthCM, DistanceUnits, UnitString);

		// Format text to 2 decimal places
		FString DisplayText = FString::Printf(TEXT("%.2f%s"), ConvertedDistance, *UnitString);

		// Create new Text Render Component for the segment
		UTextRenderComponent* NewSegmentText = NewObject<UTextRenderComponent>(TextContainer);
		NewSegmentText->RegisterComponent(); // Important for dynamically created components
		NewSegmentText->AttachToComponent(TextContainer, FAttachmentTransformRules::KeepRelativeTransform);

		NewSegmentText->SetText(FText::FromString(DisplayText));
		NewSegmentText->SetHorizontalAlignment(EHTA_Center);
		NewSegmentText->SetVerticalAlignment(EVRTA_TextCenter);
		NewSegmentText->SetWorldSize(50.0f); // Adjust size as needed
		NewSegmentText->SetTextRenderColor(FColor::Yellow); // Or any color you prefer

		// Position text at the midpoint of the segment
		FVector Midpoint = (StartLocation + EndLocation) / 2.0f;
		NewSegmentText->SetWorldLocation(Midpoint);

		// Add to array for future cleanup
		SegmentDistanceTexts.Add(NewSegmentText);
	}
}

void ADistanceTool::UpdateTotalText()
{
	float TotalSplineLengthCM = DistanceSpline->GetSplineLength();

	FString UnitString;
	float ConvertedTotalDistance = ConvertDistanceToUnits(TotalSplineLengthCM, DistanceUnits, UnitString);

	// Format text to 2 decimal places
	FString DisplayText = FString::Printf(TEXT("Total: %.2f%s"), ConvertedTotalDistance, *UnitString);

	// Create the Total Distance Text Render Component
	TotalDistanceText = NewObject<UTextRenderComponent>(TextContainer); // Make it a child of TextContainer
	TotalDistanceText->RegisterComponent();
	TotalDistanceText->AttachToComponent(TextContainer, FAttachmentTransformRules::KeepRelativeTransform);

	TotalDistanceText->SetText(FText::FromString(DisplayText));
	TotalDistanceText->SetHorizontalAlignment(EHTA_Center);
	TotalDistanceText->SetVerticalAlignment(EVRTA_TextCenter);
	TotalDistanceText->SetWorldSize(80.0f); // Slightly larger
	TotalDistanceText->SetTextRenderColor(FColor::Cyan); // Different color

	// Position the total text near the last spline point, slightly above
	int32 NumSplinePoints = DistanceSpline->GetNumberOfSplinePoints();
	if (NumSplinePoints > 0)
	{
		FVector LastPointLocation = DistanceSpline->GetLocationAtSplinePoint(NumSplinePoints - 1, ESplineCoordinateSpace::World);
		TotalDistanceText->SetWorldLocation(LastPointLocation + FVector(0.0f, 0.0f, 200.0f)); // Offset upwards
	}
	else
	{
		// If no spline points, place it at actor's origin + offset
		TotalDistanceText->SetWorldLocation(GetActorLocation() + FVector(0.0f, 0.0f, 200.0f));
	}
}

