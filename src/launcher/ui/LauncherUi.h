// The unified launcher's window contents: sidebar, header, the Home,
// Darner, LARP, Settings and Support pages, the confirmation and release
// notes dialogs, the notifications panel and the toasts. Drawn immediate
// mode: every frame draws the whole window from a LauncherView and records
// where its buttons are; input goes to the buttons of the last frame.
// Animations are tweens on the frame clock, and Draw says whether another
// frame is needed, so an idle window draws nothing. The background's slow
// ambient light is the one thing that moves on its own: the window asks for
// it with AmbientWanted, at a low frame rate and only while it's in front,
// and never when motion is reduced.
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "launcher/LauncherApp.h"
#include "launcher/ui/Gfx.h"

namespace vicex::ui {

enum class Page { Home, Darner, Larp, Vodka, Settings, Support };

// What the window offers the interface.
struct UiHost {
    std::function<void()> minimize;
    std::function<void()> toggleMaximize;
    std::function<void()> close;  // closes for real
    std::function<bool()> isMaximized;
    std::function<std::optional<std::filesystem::path>(const std::wstring& title)> pickFolder;
    std::function<void(const std::filesystem::path&)> openFolder;
    std::function<void(const std::string& url)> openUrl;
    std::function<bool(const std::wstring& text)> copyText;
    std::function<void()> requestFrame;
};

// The commands the interface sends. In the launcher they're LauncherApp's;
// --render-screens leaves them empty.
struct UiCommands {
    std::function<bool()> checkForUpdates;
    std::function<void(launcher::ProductId)> install;
    std::function<void(launcher::ProductId)> cancel;
    std::function<void(launcher::ProductId)> restore;
    std::function<void(launcher::ProductId)> launch;
    std::function<void(launcher::ProductId)> stopLaunch;
    std::function<void(launcher::ProductId, const std::filesystem::path&)> setHostFolder;
    std::function<void()> updateLauncher;
    std::function<void(const launcher::LauncherSettings&)> changeSettings;
    std::function<void()> markNoticesRead;
    std::function<void()> closeWelcome;
};

class LauncherUi {
public:
    LauncherUi(Gfx& gfx, UiHost host, UiCommands commands, std::wstring userName, std::string launcherVersion);

    // Draws a frame. `t` is a monotonic clock in seconds, `unixNow` the
    // time for "5 min ago". True while something still moves.
    bool Draw(const launcher::LauncherView& view, double t, std::int64_t unixNow);

    void MouseMove(float x, float y);
    void MouseLeave();
    void MouseDown(float x, float y);
    void MouseUp(float x, float y);
    void Wheel(float x, float y, float delta);  // delta in notches, + is up
    void Key(unsigned vk, bool ctrl);
    void AddToasts(const std::vector<launcher::Notice>& toasts, double t);
    // Asks before closing while a download runs. True: close now.
    bool RequestClose(const launcher::LauncherView& view);

    // For the window: whether (x, y) drags it, and whether the pointer is on a button.
    bool IsCaption(float x, float y) const;
    bool OverButton() const { return !hovered_.empty(); }
    bool ModalOpen() const { return modal_.kind != ModalKind::None; }
    // Toasts expire and times read "5 min ago": the window redraws on a timer while this is true.
    bool HasToasts() const { return !toasts_.empty(); }

    void SetSystemReduceMotion(bool on) { systemReduceMotion_ = on; }
    // Whether the last frame drew something that loops while work goes on
    // (a spinner, progress, the check's sweep): draw again at about 30 frames
    // a second, not at the display's rate.
    bool Looping() const { return busy_; }
    // Whether the background's ambient light should keep moving.
    bool AmbientWanted() const;
    // "Installed in ..." or "Portable", for Settings > About.
    void SetInstallInfo(std::wstring text) { installInfo_ = std::move(text); }

    // What Support > Copy diagnostics copies: versions, folders (the user folder
    // hidden), hosts, last errors and the end of each vicex.log.
    std::wstring Diagnostics(const launcher::LauncherView& view) const;

    // For --render-screens: put the interface in a given state.
    void ShowPage(Page page);
    void ShowNotifications(bool open);
    void ShowInstallDialog(launcher::ProductId id);
    void ShowLauncherDialog();
    void ShowNotesDialog(launcher::ProductId id);
    void ShowWelcome();
    // A finished check's result on the button, as if it had just ended.
    void ShowCheckResult();
    void SetHover(const std::string& id) { hovered_ = id; }
    void SkipAnimations() { skipAnimations_ = true; }

private:
    enum class ModalKind { None, Install, Notes, LauncherUpdate, Restore, CloseWhileBusy, Welcome };
    struct Modal {
        ModalKind kind = ModalKind::None;
        launcher::ProductId product = launcher::ProductId::Darner;
    };
    struct Tween {
        float from = 0, to = 0;
        double start = -1;
        float duration = 0.25f;
        bool set = false;
        float Value(double t) const;
        bool Active(double t) const { return start >= 0 && t < start + duration; }
    };
    struct Hit {
        std::string id;
        Rect rect;
        std::function<void()> action;
        bool backdrop = false;  // a dialog's dimmed backdrop: still lets the window be dragged
    };
    struct WheelArea {
        Rect rect;
        std::string id;
        float max = 0;
    };
    struct Toast {
        launcher::Notice notice;
        double shown = 0;
        double life = 5.0;
        bool closing = false;
        double closedAt = 0;
    };

    // Animation helpers.
    float Animate(const std::string& id, float target, float duration);
    float HoverOf(const std::string& id, float duration = 0.14f);
    float Motion(float duration) const;  // duration, or 0 when motion is reduced
    bool Reduced() const;
    // Entrance of the page's i-th block: 0 to 1, staggered after a page change.
    float Enter(int index) const;
    void PushEnter(int index);

    // Building blocks.
    void AddHit(const std::string& id, Rect r, std::function<void()> action, bool backdrop = false);
    enum class Style { Primary, Secondary, Ghost, Danger, Gold };
    void Button(const std::string& id, Rect r, const std::wstring& label, Icon icon, Style style,
                std::function<void()> action, bool enabled = true, bool spinning = false, Color accent = Color{0, 0, 0, 0});
    void IconButton(const std::string& id, Rect r, Icon icon, std::function<void()> action, const std::wstring& tip = L"",
                    bool enabled = true, Color tint = Color{0, 0, 0, 0});
    void Toggle(const std::string& id, float x, float y, bool on, std::function<void()> action);
    void Segmented(const std::string& id, Rect r, const std::vector<std::wstring>& options, int selected,
                   std::function<void(int)> action);
    float Badge(float right, float y, const std::wstring& text, Color color);  // right-aligned; returns width
    void Panel(Rect r, float radius = 18.0f, Color tint = Color{0, 0, 0, 0});
    void PanelHeader(Rect r, Icon icon, Color color, const std::wstring& title);
    void IconChip(float cx, float cy, float size, Icon icon, Color color, bool round = false);
    void Emblem(Rect r, Color accent, float glow);
    void Motif(const launcher::Product& p, Rect r, Color accent, float energy);
    void StatTile(Rect r, const std::wstring& label, const std::wstring& value, Color valueColor, const std::wstring& tag,
                  Color tagColor);
    void Progress(Rect r, float fraction, Color color, bool indeterminate);
    void Spinner(float cx, float cy, float r, Color c);
    void Link(const std::string& id, float x, float y, const std::wstring& text, std::function<void()> action,
              Font font = Font::SmallStrong);
    float ScrollText(const std::string& id, Rect r, const std::wstring& text, Font font, Color c);

    // The window's parts.
    void DrawBackground();
    void DrawCheckButton(Rect r);
    void DrawWelcome(Rect r, float p);
    void DrawSidebar();
    void DrawHeader();
    void DrawWindowControls();
    void DrawPage(Page page);
    void DrawHome(Rect area);
    void DrawEditionCard(const launcher::EditionView& e, Rect r, bool large);
    void DrawCardButtons(const launcher::EditionView& e, Rect row, bool large, bool mini = false);
    void DrawGtaHub(Rect r);
    void DrawActivity(Rect r);
    void DrawEditionPage(launcher::ProductId id, Rect area);
    void DrawHostPanel(const launcher::EditionView& e, Rect r);
    void DrawInstallPanel(const launcher::EditionView& e, Rect r);
    void DrawNotesPanel(const launcher::EditionView& e, Rect r);
    void DrawSettings(Rect area);
    void DrawSupport(Rect area);
    void DrawNotifications();
    void DrawModal();
    void DrawToasts();
    void DrawSkeleton(Rect r);

    // Words.
    std::wstring StatusLine() const;
    int UpdateCount() const;
    std::wstring Ago(std::int64_t at) const;
    static std::wstring StateText(launcher::CardState s);
    Color StateColor(launcher::CardState s) const;
    const launcher::EditionView* Edition(launcher::ProductId id) const;
    void GoTo(Page page);
    void OpenModal(ModalKind kind, launcher::ProductId id);
    void CloseModal();

    Gfx& g_;
    UiHost host_;
    UiCommands cmd_;
    std::wstring userName_;
    std::string launcherVersion_;

    // The last frame's view, kept here: clicks and keys run their actions after
    // Draw returns, when the view the caller passed may already be gone.
    launcher::LauncherView viewCopy_;
    const launcher::LauncherView* view_ = nullptr;  // &viewCopy_ once the first frame is drawn
    double t_ = 0;
    std::int64_t now_ = 0;
    bool animating_ = false;  // a transition: draw again at the display's rate
    bool busy_ = false;       // a steady loop (spinner, progress, sweep): about 30 frames a second is enough
    bool skipAnimations_ = false;
    bool systemReduceMotion_ = false;

    Page page_ = Page::Home;
    Page previousPage_ = Page::Home;
    double pageChangedAt_ = -10;
    bool notificationsOpen_ = false;
    double notificationsAt_ = -10;
    Modal modal_;
    double modalAt_ = -10;
    std::vector<Toast> toasts_;

    std::map<std::string, Tween> tweens_;
    std::map<std::string, float> scroll_;
    std::vector<Hit> hits_;
    std::vector<WheelArea> wheels_;
    std::string hovered_;
    std::string pressed_;
    float mouseX_ = -1, mouseY_ = -1;
    bool baseLocked_ = false;  // a dialog or panel covers the page
    bool inBase_ = false;      // drawing the page, sidebar or header
    std::wstring tip_;         // the hovered button's tooltip, drawn last
    float tipX_ = 0, tipY_ = 0;
    Rect bell_;
    std::function<void()> pending_;  // a click's action, run after the event
    std::wstring installInfo_;
    double firstFrame_ = -1;  // when the window first drew: the opening animation
    bool wasChecking_ = false;
    double checkEndedAt_ = -100;
    int checkResult_ = 0;     // 1 up to date, 2 updates, 3 failed
    bool welcomeShown_ = false;
};

// UTF-8 to the wide strings Windows and DirectWrite use.
std::wstring Widen(const std::string& text);
std::string Narrow(const std::wstring& text);

}  // namespace vicex::ui
