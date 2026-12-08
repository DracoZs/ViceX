#include "launcher/LauncherState.h"

#include <fstream>

namespace vicex::launcher {

namespace fs = std::filesystem;

void LauncherState::AddActivity(std::int64_t at, const std::string& kind, const std::string& product,
                                const std::string& text) {
    // The same news twice in a row (a check repeated) is shown once.
    if (!activity.empty() && activity.front().kind == kind && activity.front().product == product &&
        activity.front().text == text) {
        activity.front().at = at;
        return;
    }
    activity.insert(activity.begin(), Activity{at, kind, product, text});
    if (activity.size() > kMaxActivity) activity.resize(kMaxActivity);
}

namespace {

Json StringMap(const std::map<std::string, std::string>& map) {
    Json j = Json::Object();
    for (const auto& [k, v] : map) j.Set(k, Json::String(v));
    return j;
}

std::map<std::string, std::string> ReadStringMap(const Json& j) {
    std::map<std::string, std::string> map;
    for (const auto& [k, v] : j.Members()) {
        if (v.IsString()) map[k] = v.AsString();
    }
    return map;
}

}  // namespace

Json LauncherState::ToJson() const {
    Json j = Json::Object();
    j.Set("format", Json::Number(1));
    Json s = Json::Object();
    s.Set("checkOnStart", Json::Bool(settings.checkOnStart));
    s.Set("includeBetas", Json::Bool(settings.includeBetas));
    s.Set("reduceMotion", Json::Bool(settings.reduceMotion));
    s.Set("startHost", Json::Bool(settings.startHost));
    s.Set("larpScript", Json::String(settings.larpScript));
    s.Set("checkHosts", Json::Bool(settings.checkHosts));
    j.Set("settings", s);
    j.Set("installs", StringMap(installs));
    j.Set("hostFolders", StringMap(hostFolders));
    j.Set("seenVersions", StringMap(seenVersions));
    Json c = Json::Object();
    for (const auto& [repo, list] : cache) {
        Json entry = Json::Object();
        entry.Set("fetchedAt", Json::Number(static_cast<double>(list.fetchedAt)));
        entry.Set("body", Json::String(list.body));
        c.Set(repo, entry);
    }
    j.Set("cache", c);
    Json a = Json::Array();
    for (const Activity& item : activity) {
        Json e = Json::Object();
        e.Set("at", Json::Number(static_cast<double>(item.at)));
        e.Set("kind", Json::String(item.kind));
        e.Set("product", Json::String(item.product));
        e.Set("text", Json::String(item.text));
        a.Push(e);
    }
    j.Set("activity", a);
    j.Set("migrated", Json::Bool(migrated));
    j.Set("welcomed", Json::Bool(welcomed));
    j.Set("lastCheck", Json::Number(static_cast<double>(lastCheck)));
    return j;
}

LauncherState LauncherState::FromJson(const Json& j) {
    LauncherState st;
    const Json& s = j.Get("settings");
    st.settings.checkOnStart = s.Get("checkOnStart").AsBool(true);
    st.settings.includeBetas = s.Get("includeBetas").AsBool(false);
    st.settings.reduceMotion = s.Get("reduceMotion").AsBool(false);
    st.settings.startHost = s.Get("startHost").AsBool(true);
    st.settings.larpScript = s.Get("larpScript").AsString();
    st.settings.checkHosts = s.Get("checkHosts").AsBool(true);
    st.installs = ReadStringMap(j.Get("installs"));
    st.hostFolders = ReadStringMap(j.Get("hostFolders"));
    st.seenVersions = ReadStringMap(j.Get("seenVersions"));
    for (const auto& [repo, entry] : j.Get("cache").Members()) {
        CachedList list;
        list.fetchedAt = static_cast<std::int64_t>(entry.Get("fetchedAt").AsNumber());
        list.body = entry.Get("body").AsString();
        if (!list.body.empty()) st.cache[repo] = list;
    }
    for (const Json& e : j.Get("activity").Items()) {
        Activity item;
        item.at = static_cast<std::int64_t>(e.Get("at").AsNumber());
        item.kind = e.Get("kind").AsString();
        item.product = e.Get("product").AsString();
        item.text = e.Get("text").AsString();
        if (!item.text.empty() && st.activity.size() < kMaxActivity) st.activity.push_back(item);
    }
    st.migrated = j.Get("migrated").AsBool(false);
    st.welcomed = j.Get("welcomed").AsBool(false);
    st.lastCheck = static_cast<std::int64_t>(j.Get("lastCheck").AsNumber());
    return st;
}

LauncherState LoadState(const fs::path& file) {
    std::error_code ec;
    if (!fs::exists(file, ec)) return {};
    std::ifstream in(file, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    in.close();
    const auto json = ParseJson(text);
    if (!json || !json->IsObject()) {
        fs::path damaged = file;
        damaged += ".damaged";
        fs::copy_file(file, damaged, fs::copy_options::overwrite_existing, ec);
        return {};
    }
    return LauncherState::FromJson(*json);
}

bool SaveState(const fs::path& file, const LauncherState& state) {
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    fs::path temp = file;
    temp += ".tmp";
    {
        std::ofstream out(temp, std::ios::binary | std::ios::trunc);
        if (!out) return false;
        const std::string text = state.ToJson().Dump();
        out.write(text.data(), static_cast<std::streamsize>(text.size()));
        if (!out) return false;
    }
    fs::rename(temp, file, ec);  // replaces the old file in one step
    return !ec;
}

}  // namespace vicex::launcher
