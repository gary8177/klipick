// klipick: global shortcuts for KDE Plasma (Wayland/X11)
//
//   F1      -> Spectacle region capture, copied to the clipboard
//   Ctrl+`  -> Klipper clipboard history popup
//
// The shortcuts are registered through KGlobalAccel so they show up in
// System Settings > Keyboard > Shortcuts and can be changed there.

#include <KGlobalAccel>

#include <QAction>
#include <QApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCall>
#include <QKeySequence>
#include <QProcess>
#include <QProcessEnvironment>

#include <cstdio>

static constexpr const char *kVersion = "1.0.0";

static QString g_originalPlatform; // QT_QPA_PLATFORM before we force "offscreen"

static void printUsage()
{
    std::printf(
        "klipick %s\n"
        "\n"
        "KDE Plasma global shortcuts: region screenshot + clipboard history.\n"
        "\n"
        "Usage:\n"
        "  klipick               run in the background and register shortcuts\n"
        "  klipick --screenshot  take a region screenshot right now (to clipboard)\n"
        "  klipick --clipboard   show the clipboard history popup right now\n"
        "  klipick --version     print version\n"
        "  klipick --help        print this help\n",
        kVersion);
}

static void takeRegionScreenshot()
{
    // -r region, -b background (no preview window, exit when done), -c copy to clipboard.
    // Spectacle's own notification is kept so the user gets feedback.
    // The helper itself runs with QT_QPA_PLATFORM=offscreen; give Spectacle the
    // real session platform back, otherwise it could not open its selection UI.
    QProcess proc;
    proc.setProgram(QStringLiteral("spectacle"));
    proc.setArguments({QStringLiteral("-r"), QStringLiteral("-b"), QStringLiteral("-c")});
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.remove(QStringLiteral("QT_QPA_PLATFORM"));
    if (!g_originalPlatform.isEmpty() && g_originalPlatform != QLatin1String("offscreen"))
        env.insert(QStringLiteral("QT_QPA_PLATFORM"), g_originalPlatform);
    proc.setProcessEnvironment(env);
    proc.startDetached();
}

static void showClipboardHistory()
{
    // Same entry point Klipper itself uses for its "show on mouse position" shortcut.
    const QDBusMessage call = QDBusMessage::createMethodCall(
        QStringLiteral("org.kde.klipper"),
        QStringLiteral("/klipper"),
        QStringLiteral("org.kde.klipper.klipper"),
        QStringLiteral("showKlipperPopupMenu"));
    QDBusConnection::sessionBus().asyncCall(call);
}

static QAction *makeGlobalAction(QObject *parent, const QString &objectName,
                                 const QString &text, const QString &keys)
{
    auto *action = new QAction(text, parent);
    action->setObjectName(objectName);
    action->setProperty("componentName", QStringLiteral("klipick"));
    KGlobalAccel::self()->setDefaultShortcut(action, {QKeySequence(keys)});
    // Autoloading: first run stores the shortcut, later runs keep user changes
    // made in System Settings.
    KGlobalAccel::self()->setShortcut(action, {QKeySequence(keys)});
    return action;
}

int main(int argc, char **argv)
{
    // The helper never shows a window; use the headless platform so it does
    // not depend on a display being present when started by autostart/systemd.
    g_originalPlatform = qEnvironmentVariable("QT_QPA_PLATFORM");
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("klipick"));
    app.setApplicationDisplayName(QStringLiteral("KlipPick"));
    app.setOrganizationDomain(QStringLiteral("klipick.app"));
    app.setQuitOnLastWindowClosed(false);

    const QStringList args = app.arguments();
    if (args.contains(QStringLiteral("--help")) || args.contains(QStringLiteral("-h"))) {
        printUsage();
        return 0;
    }
    if (args.contains(QStringLiteral("--version")) || args.contains(QStringLiteral("-V"))) {
        std::printf("klipick %s\n", kVersion);
        return 0;
    }
    if (args.contains(QStringLiteral("--screenshot"))) {
        takeRegionScreenshot();
        return 0;
    }
    if (args.contains(QStringLiteral("--clipboard"))) {
        showClipboardHistory();
        return 0;
    }

    // Singleton: KGlobalAccel shortcuts belong to one live process. Using a
    // session-bus name avoids depending on any writable state directory.
    if (!QDBusConnection::sessionBus().registerService(QStringLiteral("org.klipick.Instance")))
        return 0;

    QAction *shot = makeGlobalAction(&app, QStringLiteral("ScreenshotRegion"),
                                     QStringLiteral("区域截图到剪贴板"), QStringLiteral("F1"));
    QObject::connect(shot, &QAction::triggered, &app, &takeRegionScreenshot);

    QAction *clip = makeGlobalAction(&app, QStringLiteral("ClipboardHistory"),
                                     QStringLiteral("显示剪贴板历史"), QStringLiteral("Ctrl+`"));
    QObject::connect(clip, &QAction::triggered, &app, &showClipboardHistory);

    return app.exec();
}
