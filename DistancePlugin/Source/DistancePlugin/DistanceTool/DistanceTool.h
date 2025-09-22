// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/Engine/Classes/GameFramework/Actor.h"
#include "DistanceTool.generated.h"

class UTextRenderComponent;
class USplineComponent;
// Define the Enum for distance units
UENUM(BlueprintType)
enum class EDistanceUnits : uint8
{
	Centimeters UMETA(DisplayName = "Centimeters"),
	Meters UMETA(DisplayName = "Meters"),
	Kilometers UMETA(DisplayName = "Kilometers"),
	Feet UMETA(DisplayName = "Feet"),
	Yards UMETA(DisplayName = "Yards"),
	Miles UMETA(DisplayName = "Miles")
};

UCLASS(Blueprintable)
class DISTANCEPLUGIN_API ADistanceTool : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this actor's properties
	ADistanceTool();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Called in the editor when an instance of this actor is moved or its properties change
	virtual void OnConstruction(const FTransform& Transform) override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// The Spline Component that defines the path for distance measurement
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	USplineComponent* DistanceSpline;

	// A Scene Component to hold and organize all dynamically created Text Render Components
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	USceneComponent* TextContainer;

	// The desired unit of measurement for distances
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Distance Settings")
	EDistanceUnits DistanceUnits;

protected:
	// Array to hold references to the text render components for each segment
	UPROPERTY()
	TArray<UTextRenderComponent*> SegmentDistanceTexts;

	// Reference to the text render component for the total distance
	UPROPERTY()
	UTextRenderComponent* TotalDistanceText;

	/**
	 * @brief Converts a distance from centimeters to the specified unit.
	 * @param DistanceCM The distance in centimeters.
	 * @param Units The target unit of measurement.
	 * @param OutUnitString The string representation of the unit (e.g., " m", " km").
	 * @return The converted distance value.
	 */
	UFUNCTION(BlueprintCallable, Category = "Distance Calculation", meta = (DisplayName = "Convert Distance To Units", CompactNode = "true", Keywords = "convert units distance"))
	float ConvertDistanceToUnits(float DistanceCM, EDistanceUnits Units, FString& OutUnitString) const;

	/**
	 * @brief Clears all dynamically created text render components.
	 */
	void ClearTextComponents();

	/**
	 * @brief Creates and updates text render components for segment distances.
	 */
	void UpdateSegmentTexts();

	/**
	 * @brief Creates and updates the text render component for the total distance.
	 */
	void UpdateTotalText();
};
