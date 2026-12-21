#include "app/app_state.h"

namespace app_state {

namespace {
Page current = DEFAULT_PAGE;
}

// Returns the currently displayed page.
Page activePage() {
    return current;
}

// Sets the displayed page; does not redraw the screen.
void setPage(Page page) {
    current = page;
}

}  // namespace app_state
