// SPDX-FileCopyrightText: 2009 Chani Armitage <chani@kde.org>
// SPDX-License-Identifier: LGPL-2.0-or-later
//
// Panel context menu: the panel entries of Plasma's own org.kde.contextmenu
// (plasma-workspace/containmentactions/contextmenu) plus "Task Manager".
#include <KConfigGroup>
#include <KIO/ApplicationLauncherJob>
#include <KPluginFactory>
#include <KService>
#include <Plasma/Containment>
#include <Plasma/ContainmentActions>
#include <QAction>
#include <QIcon>

using namespace Qt::StringLiterals;

class TaskManagerMenu : public Plasma::ContainmentActions
{
    Q_OBJECT
public:
    TaskManagerMenu(QObject *parent, const QVariantList &args)
        : Plasma::ContainmentActions(parent, args)
        , m_taskManager(new QAction(u"Task Manager"_s, this))
    {
        connect(m_taskManager, &QAction::triggered, this, [this] {
            if (const auto service = findApp()) {
                (new KIO::ApplicationLauncherJob(service))->start();
            }
        });
    }

    void restore(const KConfigGroup &config) override
    {
        m_app = config.readEntry("app", QString());
    }

    void save(KConfigGroup &config) override
    {
        if (!m_app.isEmpty()) {
            config.writeEntry("app", m_app);
        }
    }

    QList<QAction *> contextualActions() override
    {
        Plasma::Containment *c = containment();
        QList<QAction *> actions;
        if (const auto service = findApp()) {
            m_taskManager->setIcon(QIcon::fromTheme(service->icon()));
            actions << m_taskManager;
        }
        auto add = [&](const QString &name) {
            if (QAction *a = c->internalAction(name)) {
                actions << a;
            }
        };
        add(u"add widgets"_s);
        actions << c->contextualActions();
        add(u"configure"_s);
        if (c->isUserConfiguring()) {
            add(u"remove"_s);
        }
        return actions;
    }

private:
    // The configured app, else Mission Center, else Plasma System Monitor.
    KService::Ptr findApp() const
    {
        for (const QString &id : {m_app, u"io.missioncenter.MissionCenter"_s, u"org.kde.plasma-systemmonitor"_s}) {
            if (id.isEmpty()) {
                continue;
            }
            if (auto service = KService::serviceByDesktopName(id)) {
                return service;
            }
        }
        return {};
    }

    QAction *const m_taskManager;
    QString m_app;
};

K_PLUGIN_CLASS_WITH_JSON(TaskManagerMenu, "taskmanagermenu.json")
#include "taskmanagermenu.moc"
