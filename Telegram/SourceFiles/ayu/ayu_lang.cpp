// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/ayu_lang.h"

#include "qjsondocument.h"
#include "core/application.h"
#include "core/core_settings.h"
#include "lang/lang_instance.h"
#include "storage/localstorage.h"

#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSaveFile>

namespace {

constexpr auto kMaxLanguageBytes = 8 * 1024 * 1024;

bool IsSafeLanguageId(const QString &id) {
	// Идентификатор используется в URL и имени файла кэша.
	static const auto pattern = QRegularExpression(
		u"\\A(?!(?:con|prn|aux|nul|com[0-9]|lpt[0-9])\\z)[A-Za-z0-9_-]{1,128}\\z"_q,
		QRegularExpression::CaseInsensitiveOption);
	return pattern.match(id).hasMatch();
}

} // namespace

// hard-coded languages
std::map<QString, QString> langMapping = {
	{"pt-br", "pt"},
	{"zh-hans-beta", "zh-hans"},
	{"zh-hant-beta", "zh-hant"},
	{"zh-hans-raw", "zh-hans"},
	{"zh-hant-raw", "zh-hant"},
};

constexpr auto postfixes = {
	"zero",
	"one",
	"two",
	"few",
	"many",
	"other"
};

AyuLanguage *AyuLanguage::instance = nullptr;

AyuLanguage::AyuLanguage() = default;

void AyuLanguage::init() {
	if (!instance) {
		instance = new AyuLanguage;
		Lang::GetInstance().updated(
		) | rpl::on_next([] {
			const auto id = Lang::GetInstance().id();
			const auto baseId = Lang::GetInstance().baseId();
			if (!id.isEmpty() && instance) {
				instance->loadCachedLanguage();
				instance->fetchLanguage(id, baseId);
			}
		}, instance->_lifetime);
	}
	instance->loadCachedLanguage();
	instance->applyBundledLanguage();
}

AyuLanguage *AyuLanguage::currentInstance() {
	return instance;
}

QString AyuLanguage::getCacheDir() const {
	return cWorkingDir() + u"tdata/ayu/languages/"_q;
}

QString AyuLanguage::getCachePath(const QString &langId) const {
	return IsSafeLanguageId(langId)
		? getCacheDir() + langId + u".json"_q
		: QString();
}

void AyuLanguage::applyBundledLanguage() {
	static const auto translations = [] {
		auto file = QFile(u":/gui/langs/ayu_local.json"_q);
		return file.open(QIODevice::ReadOnly)
			? QJsonDocument::fromJson(file.readAll()).object()
			: QJsonObject();
	}();
	const auto normalize = [](QString id) {
		id = id.toLower().replace(u'_', u'-');
		const auto mapping = langMapping.find(id);
		return mapping != end(langMapping) ? mapping->second : id;
	};
	const auto &language = Lang::GetInstance();
	const auto id = normalize(language.id());
	const auto baseId = normalize(language.baseId());
	const auto candidates = {
		id,
		baseId,
		id.section(u'-', 0, 0),
		baseId.section(u'-', 0, 0),
		u"en"_q,
	};
	for (const auto &candidate : candidates) {
		const auto values = translations.value(candidate).toObject();
		if (values.isEmpty()) {
			continue;
		}
		for (auto i = values.begin(); i != values.end(); ++i) {
			const auto key = (u"ayu_"_q + i.key()).toUtf8();
			Lang::GetInstance().resetValue(key);
			Lang::GetInstance().applyValue(key, i.value().toString().toUtf8());
		}
		break;
	}
}

void AyuLanguage::loadCachedLanguage() {
	const auto langPackId = Lang::GetInstance().id();
	const auto langPackBaseId = Lang::GetInstance().baseId();
	auto &language = Lang::GetInstance();
	language.resetValue("ayu_CreationDateUserConfirmed");
	language.resetValue("ayu_CreationDateSelfConfirmed");
	if (langPackId == u"ru"_q || langPackBaseId == u"ru"_q) {
		language.applyValue(
			"ayu_CreationDateUserConfirmed",
			u"**{item1}** создал(а) свой аккаунт **{item2}**."_q.toUtf8());
		language.applyValue(
			"ayu_CreationDateSelfConfirmed",
			u"Вы создали свой аккаунт **{item}**."_q.toUtf8());
	}
	auto finalLangPackId = langMapping.contains(langPackId) ? langMapping[langPackId] : langPackId;

	if (!IsSafeLanguageId(finalLangPackId)) {
		finalLangPackId = langPackBaseId;
	}
	if (!IsSafeLanguageId(finalLangPackId)) {
		return;
	}

	const auto cachePath = getCachePath(finalLangPackId);
	QFile file(cachePath);
	if (!file.exists()) {
		const auto basePath = getCachePath(langPackBaseId);
		if (basePath.isEmpty() || !QFile::exists(basePath)) {
			return;
		}
		file.setFileName(basePath);
	}

	if (file.open(QIODevice::ReadOnly)) {
		const auto data = file.read(kMaxLanguageBytes + 1);
		file.close();
		if (data.size() > kMaxLanguageBytes) {
			return;
		}

		QJsonParseError error{};
		const auto doc = QJsonDocument::fromJson(data, &error);
		if (error.error == QJsonParseError::NoError) {
			LOG(("Loading cached AyuGram language: %1").arg(finalLangPackId));
			applyLanguageJson(doc);
		}
	}
}

void AyuLanguage::saveCachedLanguage(const QByteArray &json, const QString &langId) {
	const auto cachePath = getCachePath(langId);
	if (cachePath.isEmpty() || json.size() > kMaxLanguageBytes) {
		return;
	}
	const auto cacheDir = getCacheDir();
	QDir().mkpath(cacheDir);

	QSaveFile file(cachePath);
	if (file.open(QIODevice::WriteOnly)
		&& file.write(json) == json.size()
		&& file.commit()) {
		LOG(("Cached AyuGram language: %1").arg(langId));
	}
}

void AyuLanguage::fetchLanguage(const QString &id, const QString &baseId) {
	applyBundledLanguage();
	if (_chkReply) {
		_chkReply->disconnect();
		_chkReply->abort();
		_chkReply->deleteLater();
		_chkReply = nullptr;
	}
	needFallback = id.isEmpty() && !baseId.isEmpty();

	auto finalLangPackId = langMapping.contains(id) ? langMapping[id] : id;
	_currentLangId = !finalLangPackId.isEmpty()
		? finalLangPackId
		: !baseId.isEmpty() ? baseId : u"en"_q;
	if (!IsSafeLanguageId(_currentLangId)) {
		_currentLangId = IsSafeLanguageId(baseId) ? baseId : u"en"_q;
		needFallback = true;
	}

	if (Core::App().settings().proxy().isEnabled()) {
		const auto proxy = Core::App().settings().proxy().selected();
		if (proxy.type == MTP::ProxyData::Type::Socks5 || proxy.type == MTP::ProxyData::Type::Http) {
			const auto networkProxy = ToNetworkProxy(ToDirectIpProxy(Core::App().settings().proxy().selected()));
			networkManager.setProxy(networkProxy);
		}
	}

	QUrl url;
	const auto targetLangId = _currentLangId;

	url.setUrl(qsl("https://raw.githubusercontent.com/PH4N7OMx/Languages/main/values/langs/%1/Shared.json").arg(
		targetLangId));

	QNetworkRequest req(url);
	req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
	req.setTransferTimeout(15000);
	_chkReply = networkManager.get(req);
	const auto reply = _chkReply;
	reply->setReadBufferSize(kMaxLanguageBytes + 1);
	connect(reply, &QIODevice::readyRead, this, [reply] {
		if (reply->bytesAvailable() > kMaxLanguageBytes) {
			reply->abort();
		}
	});
	connect(_chkReply, &QNetworkReply::finished, this, &AyuLanguage::fetchFinished);
}

void AyuLanguage::fetchFinished() {
	const auto reply = base::take(_chkReply);
	if (!reply) {
		return;
	}
	reply->deleteLater();
	const auto baseId = Lang::GetInstance().baseId();
	const auto status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
	if (status == 404 && !needFallback
		&& IsSafeLanguageId(baseId) && baseId != _currentLangId) {
		fetchLanguage(QString(), baseId);
		return;
	}
	if (reply->error() != QNetworkReply::NoError) {
		fetchError(reply->error());
		return;
	}
	if (status < 200 || status >= 300
		|| reply->bytesAvailable() > kMaxLanguageBytes) {
		fetchError(QNetworkReply::UnknownContentError);
		return;
	}
	const auto result = reply->readAll().trimmed();
	auto error = QJsonParseError();
	const auto doc = QJsonDocument::fromJson(result, &error);
	if (error.error == QJsonParseError::NoError && doc.isObject()) {
		saveCachedLanguage(result, _currentLangId);
		applyLanguageJson(doc);
	} else {
		LOG(("Incorrect language JSON File."));
	}
}

void AyuLanguage::fetchError(QNetworkReply::NetworkError e) {
	LOG(("Network error: %1").arg(e));
}

void AyuLanguage::applyLanguageJson(QJsonDocument doc) {
	const auto json = doc.object();
	for (const QString &brokenKey : json.keys()) {
		auto key = qsl("ayu_") + brokenKey;
		auto val = json.value(brokenKey).toString().replace(qsl("&amp;"), qsl("&"));

		if (key.endsWith("_Android")) {
			continue;
		}

		for (const auto &postfix : postfixes) {
			if (key.endsWith(qsl("_") + postfix)) {
				key = key.replace(qsl("_") + postfix, qsl("#") + postfix);
				break;
			}
		}

		if (key.endsWith("_PC")) {
			key = key.replace("_PC", "");
		}

		if (val.contains(qsl("%1$d")) && !val.contains(qsl("%2$d"))) {
			val = val.replace(qsl("%1$d"), qsl("{count}"));
		} else if (val.contains(qsl("%1$d")) && val.contains(qsl("%2$d"))) {
			val = val.replace(qsl("%1$d"), qsl("{count1}")).replace(qsl("%2$d"), qsl("{count2}"));
		} else if (val.contains(qsl("%1$s")) && !val.contains(qsl("%2$s"))) {
			val = val.replace(qsl("%1$s"), qsl("{item}"));
		} else if (val.contains(qsl("%1$s")) && val.contains(qsl("%2$s"))) {
			val = val.replace(qsl("%1$s"), qsl("{item1}")).replace(qsl("%2$s"), qsl("{item2}"));
		}

		Lang::GetInstance().resetValue(key.toUtf8());
		Lang::GetInstance().applyValue(key.toUtf8(), val.toUtf8());

		if (brokenKey == u"KeepDeletedMessages"_q) {
			Lang::GetInstance().applyValue("ayu_SaveDeletedMessages", val.toUtf8());
		} else if (brokenKey == u"KeepMessagesHistory"_q) {
			Lang::GetInstance().applyValue("ayu_SaveMessagesHistory", val.toUtf8());
		} else if (brokenKey == u"SaveForBots"_q) {
			Lang::GetInstance().applyValue("ayu_MessageSavingSaveForBots", val.toUtf8());
		} else if (brokenKey == u"MarkReadAfterSend"_q) {
			Lang::GetInstance().applyValue("ayu_MarkReadAfterAction", val.toUtf8());
		} else if (brokenKey == u"GhostMode"_q) {
			Lang::GetInstance().applyValue("ayu_GhostModeToggle", val.toUtf8());
		} else if (brokenKey == u"GhostModeToggle"_q) {
			Lang::GetInstance().applyValue("ayu_GhostMode", val.toUtf8());
		} else if (brokenKey == u"LocalTelegramPremium"_q) {
			Lang::GetInstance().applyValue("ayu_LocalPremium", val.toUtf8());
		} else if (brokenKey == u"LocalPremium"_q) {
			Lang::GetInstance().applyValue("ayu_LocalTelegramPremium", val.toUtf8());
		}
	}
	applyBundledLanguage();
	Lang::GetInstance().updatePluralRules();
}
