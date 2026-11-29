/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "settings/sections/settings_pudgikkgram_hub.h"

#include "core/application.h"
#include "core/core_settings.h"
#include "lang/lang_keys.h"
#include "settings/settings_builder.h"
#include "settings/settings_common_session.h"
#include "ui/wrap/vertical_layout.h"
#include "styles/style_menu_icons.h"

#include <QDesktopServices>
#include <QDir>
#include <QStandardPaths>
#include <QUrl>

namespace Settings {
namespace {

using namespace Builder;

class PudgikkgramHub final : public Section<PudgikkgramHub> {
public:
	PudgikkgramHub(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();
};

void AddPreference(
		SectionBuilder &builder,
		const QString &id,
		const QString &title,
		std::string_view key,
		QStringList keywords) {
	auto &settings = Core::App().settings();
	const auto initial = settings.readPref<bool>(key, false);
	const auto container = builder.container();
	if (!container) {
		builder.addButton({
			.id = id,
			.title = rpl::single(title),
			.keywords = std::move(keywords),
		});
		return;
	}

	const auto value = container->lifetime().make_state<
		rpl::variable<bool>>(initial);
	builder.addButton({
		.id = id,
		.title = rpl::single(title),
		.toggled = value->value(),
		.onClick = [=] {
			const auto next = !value->current();
			*value = next;
			Core::App().settings().writePref<bool>(key, next);
		},
		.keywords = std::move(keywords),
	});
}

const auto kMeta = BuildHelper({
	.id = PudgikkgramHub::Id(),
	.parentId = MainId(),
	.title = &tr::lng_settings_advanced,
	.icon = &st::menuIconManage,
}, [](SectionBuilder &builder) {
	builder.addSubsectionTitle(rpl::single(
		u"Pudgikkgram Hub"_q));
	builder.addDividerText(rpl::single(
		u"Desktop customization and privacy controls."_q));

	builder.addSubsectionTitle(rpl::single(
		u"Privacy & Ghost Mode"_q));
	builder.addDividerText(rpl::single(
		u"These preferences are saved locally. Their message-protocol "
		u"integrations are being implemented separately."_q));
	AddPreference(
		builder,
		u"pudgikkgram/ghost_mode"_q,
		u"Enable Ghost Mode preferences"_q,
		"pudgikkgram.ghost_mode.enabled",
		{ u"ghost"_q, u"privacy"_q, u"invisible"_q });
	AddPreference(
		builder,
		u"pudgikkgram/ghost_read"_q,
		u"Do not send read status (when supported)"_q,
		"pudgikkgram.ghost_mode.read_status",
		{ u"read"_q, u"receipt"_q, u"unread"_q });
	AddPreference(
		builder,
		u"pudgikkgram/ghost_typing"_q,
		u"Hide typing and recording activity (when supported)"_q,
		"pudgikkgram.ghost_mode.send_activity",
		{ u"typing"_q, u"recording"_q, u"activity"_q });
	AddPreference(
		builder,
		u"pudgikkgram/ghost_online"_q,
		u"Limit online status signals (when supported)"_q,
		"pudgikkgram.ghost_mode.online_status",
		{ u"online"_q, u"last seen"_q, u"offline"_q });

	builder.addDivider();
	builder.addSubsectionTitle(rpl::single(
		u"Anti-Delete & Message History"_q));
	AddPreference(
		builder,
		u"pudgikkgram/anti_delete"_q,
		u"Keep a local copy of received messages before deletion"_q,
		"pudgikkgram.history.keep_deleted",
		{ u"deleted"_q, u"anti-delete"_q, u"messages"_q });
	AddPreference(
		builder,
		u"pudgikkgram/edit_history"_q,
		u"Keep previous versions of edited messages"_q,
		"pudgikkgram.history.edit_versions",
		{ u"edit"_q, u"history"_q, u"versions"_q });
	builder.addButton({
		.id = u"pudgikkgram/open_archive"_q,
		.title = rpl::single(u"Open local message archive folder"_q),
		.onClick = [] {
			const auto directory = QStandardPaths::writableLocation(
				QStandardPaths::AppDataLocation)
				+ u"/Pudgikkgram"_q;
			QDir().mkpath(directory);
			QDesktopServices::openUrl(QUrl::fromLocalFile(directory));
		},
		.keywords = { u"archive"_q, u"deleted"_q, u"history"_q },
	});

	builder.addDivider();
	builder.addSubsectionTitle(rpl::single(
		u"Chat & Media"_q));
	AddPreference(
		builder,
		u"pudgikkgram/autoplay"_q,
		u"Disable automatic GIF and video playback"_q,
		"pudgikkgram.media.disable_autoplay",
		{ u"autoplay"_q, u"gif"_q, u"video"_q, u"media"_q });
	AddPreference(
		builder,
		u"pudgikkgram/ads"_q,
		u"Hide sponsored messages where possible"_q,
		"pudgikkgram.content.hide_sponsored",
		{ u"ads"_q, u"advertising"_q, u"sponsored"_q });

	builder.addDivider();
	builder.addSubsectionTitle(rpl::single(
		u"Filters & Automation"_q));
	AddPreference(
		builder,
		u"pudgikkgram/filters"_q,
		u"Enable local message filters"_q,
		"pudgikkgram.filters.enabled",
		{ u"filters"_q, u"regex"_q, u"spam"_q });

	builder.addDivider();
	builder.addSubsectionTitle(rpl::single(
		u"Security"_q));
	AddPreference(
		builder,
		u"pudgikkgram/app_lock"_q,
		u"Enable local application lock (preference)"_q,
		"pudgikkgram.security.app_lock",
		{ u"lock"_q, u"password"_q, u"security"_q });

	builder.addDividerText(rpl::single(
		u"Message text is archived locally when the matching history option "
		u"is enabled. Media files are not copied yet. Other privacy and "
		u"automation switches remain preferences until their protocol "
		u"integrations are implemented."_q));
});

const SectionBuildMethod kPudgikkgramHubSection = kMeta.build;

PudgikkgramHub::PudgikkgramHub(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

rpl::producer<QString> PudgikkgramHub::title() {
	return rpl::single(u"Pudgikkgram Hub"_q);
}

void PudgikkgramHub::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kPudgikkgramHubSection);
	Ui::ResizeFitChild(this, content);
}

} // namespace

Type PudgikkgramHubId() {
	return PudgikkgramHub::Id();
}

} // namespace Settings
