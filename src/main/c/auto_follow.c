// auto_follow.c
#include "auto_follow.h"
#include <string.h>

static const char *AUTO_FOLLOW_SCRIPT =
"(() => {"
"  let attempts = 0;"
"  const maxAttempts = 20;"
"  const tryClick = () => {"
"    attempts++;"
"    const button = document.querySelector('button[aria-label=\"Follow\"]');"
"    if (button) {"
"      const ariaLabel = button.getAttribute('aria-label') || '';"
"      button.click();"
"    } else {"
"      if (attempts < maxAttempts) {"
"        setTimeout(tryClick, 500);"
"      }"
"    }"
"  };"
"  tryClick();"
"})();";

static void javascript_finished(GObject *object, GAsyncResult *result, gpointer user_data)
{
    if (object == NULL) {
        g_print("[AUTO_FOLLOW] ERROR: object is NULL in callback\n");
        return;
    }

    if (result == NULL) {
        g_print("[AUTO_FOLLOW] ERROR: result is NULL in callback\n");
        return;
    }
    GError *error = NULL;
    webkit_web_view_evaluate_javascript_finish(WEBKIT_WEB_VIEW(object), result, &error);

    if (error != NULL) {
        g_print("[AUTO_FOLLOW] JavaScript ERROR: %s\n", error->message);
        g_error_free(error);
    } else {
        g_print("[AUTO_FOLLOW] JavaScript executed successfully (no error reported)\n");
    }
}

void inject_auto_follow_script(WebKitWebView *web_view)
{
    if (web_view == NULL) {
        return;
    }
    if (!G_IS_OBJECT(web_view)) {
        return;
    }
    if (!WEBKIT_IS_WEB_VIEW(web_view)) {
        return;
    }
    webkit_web_view_evaluate_javascript(
        web_view,
        AUTO_FOLLOW_SCRIPT,
        -1,
        NULL,
        NULL,
        NULL,
        javascript_finished,
        NULL
    );
}