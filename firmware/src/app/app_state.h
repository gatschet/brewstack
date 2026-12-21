#pragma once

#include "config.h"

// Holds the global UI state (currently selected page).
namespace app_state {

Page activePage();
void setPage(Page page);

}  // namespace app_state
