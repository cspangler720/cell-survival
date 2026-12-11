// Copyright (c) 2026 Carter Spangler
// Licensed under the MIT License. See LICENSE.txt in the project root for full license information.

#pragma once

#include "GameData.h"
#include <string>

GridData LoadGridData(const std::string& filepath);

// placeholder function; does nothing atm
void LogError(std::string errStr);
