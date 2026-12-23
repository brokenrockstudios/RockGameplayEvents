// Copyright (c) 2025 Broken Rock Studios LLC. Licensed under the MIT License, see LICENSE.


// Need better home/place

#pragma once

class RockCustomizationFunctions
{
public:
	static FText GetArrayTextValue(uint32 NumElements)
	{
		return NumElements > 1
			       ? FText::Format(NSLOCTEXT("RockGameplayEvents", "NumArrayItemsFmt", "{0} Array elements"), FText::AsNumber(NumElements))
			       : FText::Format(NSLOCTEXT("RockGameplayEvents", "SingleArrayItemFmt", "{0} Array element"), FText::AsNumber(NumElements));
	}
};
