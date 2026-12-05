export module motrix.app:snapshot;

import std;
import motrix.domain;
import motrix.engine;
import :command;

namespace motrix::app {

export enum class EngineConnectionState {
    Starting = 0,
    Connected,
    Reconnecting,
    Offline,
    PreviewMock,
};

export enum class EngineUpdateStatus {
    Idle = 0,
    Checking,
    Downloading,
    Verifying,
    Restarting,
    Succeeded,
    Failed,
};

export struct EngineSyncUpdate {
    EngineConnectionState connState = EngineConnectionState::Starting;
    const motrix::engine::EngineVersionInfo* version = nullptr;
    const motrix::engine::EngineSyncSnapshot* sync = nullptr;
    std::string_view enginePath;
    std::string_view errorMsg;
};

export template <typename T> class CowVector {
public:
    using value_type = T;
    using size_type = std::size_t;
    using const_iterator = typename std::vector<T>::const_iterator;
    using iterator = typename std::vector<T>::iterator;

    CowVector() noexcept = default;
    CowVector(const CowVector&) noexcept = default;
    CowVector(CowVector&&) noexcept = default;
    CowVector& operator=(const CowVector&) noexcept = default;
    CowVector& operator=(CowVector&&) noexcept = default;

    CowVector(const std::vector<T>& v) {
        if (!v.empty()) {
            data_ = std::make_shared<std::vector<T>>(v);
        }
    }
    CowVector(std::vector<T>&& v) {
        if (!v.empty()) {
            data_ = std::make_shared<std::vector<T>>(std::move(v));
        }
    }

    CowVector& operator=(const std::vector<T>& v) {
        if (v.empty()) {
            data_.reset();
        } else {
            data_ = std::make_shared<std::vector<T>>(v);
        }
        return *this;
    }

    CowVector& operator=(std::vector<T>&& v) {
        if (v.empty()) {
            data_.reset();
        } else {
            data_ = std::make_shared<std::vector<T>>(std::move(v));
        }
        return *this;
    }

    [[nodiscard]] const std::vector<T>& Vec() const noexcept {
        if (data_) {
            return *data_;
        }
        static const std::vector<T> kEmpty;
        return kEmpty;
    }

    operator const std::vector<T>&() const noexcept { return Vec(); }

    [[nodiscard]] std::vector<T>& Mut() {
        Detach();
        return *data_;
    }

    [[nodiscard]] size_type size() const noexcept { return data_ ? data_->size() : 0u; }
    [[nodiscard]] bool empty() const noexcept { return !data_ || data_->empty(); }
    [[nodiscard]] const T* data() const noexcept { return Vec().data(); }
    [[nodiscard]] const T& operator[](size_type i) const noexcept { return (*data_)[i]; }
    [[nodiscard]] T& operator[](size_type i) {
        Detach();
        return (*data_)[i];
    }
    [[nodiscard]] const T& front() const noexcept { return data_->front(); }
    [[nodiscard]] const T& back() const noexcept { return data_->back(); }

    [[nodiscard]] const_iterator begin() const noexcept { return Vec().begin(); }
    [[nodiscard]] const_iterator end() const noexcept { return Vec().end(); }
    [[nodiscard]] const_iterator cbegin() const noexcept { return Vec().cbegin(); }
    [[nodiscard]] const_iterator cend() const noexcept { return Vec().cend(); }
    [[nodiscard]] iterator begin() {
        if (!data_) {
            return EmptyMutVec().begin();
        }
        Detach();
        return data_->begin();
    }
    [[nodiscard]] iterator end() {
        if (!data_) {
            return EmptyMutVec().end();
        }
        Detach();
        return data_->end();
    }

    void push_back(const T& v) {
        Detach();
        data_->push_back(v);
    }
    void push_back(T&& v) {
        Detach();
        data_->push_back(std::move(v));
    }
    void pop_back() {
        if (data_ && !data_->empty()) {
            Detach();
            data_->pop_back();
        }
    }
    void clear() noexcept { data_.reset(); }
    void reserve(size_type n) {
        if (n > 0) {
            Detach();
            data_->reserve(n);
        }
    }

private:
    static std::vector<T>& EmptyMutVec() noexcept {
        static std::vector<T> empty;
        return empty;
    }

    void Detach() {
        if (!data_) {
            data_ = std::make_shared<std::vector<T>>();
        } else if (data_.use_count() > 1) {
            data_ = std::make_shared<std::vector<T>>(*data_);
        } else {
            std::atomic_thread_fence(std::memory_order_acquire);
        }
    }

    std::shared_ptr<std::vector<T>> data_;
};

export struct GlobalStatSnapshot {
    std::uint64_t downloadSpeed = 0;
    std::uint64_t uploadSpeed = 0;
    int numActive = 0;
    int numWaiting = 0;
    int numStopped = 0;
};

export struct AppStateSnapshot {
    std::uint64_t revision = 0;
    motrix::domain::TaskCategory activeCategory = motrix::domain::TaskCategory::Downloading;
    int activeSection = 0;
    ActiveModal activeModal = ActiveModal::None;
    std::string selectedTaskGid;
    std::vector<std::string> selectedTaskGids;
    std::string detailedTaskGid;
    int activeDetailTab = 0;
    bool speedLimitPaused = false;
    EngineConnectionState engineState = EngineConnectionState::Starting;
    motrix::engine::EngineVersionInfo engineInfo;
    std::string engineError;
    std::string resolvedEnginePath;
    std::string engineConfPath;
    std::string sessionFilePath;
    std::string appLogPath;
    GlobalStatSnapshot globalStat;
    motrix::domain::UserPreferences prefs = motrix::domain::DefaultUserPreferences();
    motrix::domain::SystemConfig sysConfig = motrix::domain::DefaultSystemConfig();
    CowVector<motrix::domain::DownloadTaskView> downloadingTasks;
    CowVector<motrix::domain::DownloadTaskView> waitingTasks;
    CowVector<motrix::domain::DownloadTaskView> stoppedTasks;

    std::optional<motrix::domain::DownloadTaskView> detailedTask;
    std::vector<std::string> detailedTrackers;
    std::vector<motrix::domain::TaskPeerView> detailedPeers;
    std::string pendingDroppedTorrentPath;
    std::uint64_t dropSeq = 0;
    std::string pendingPrefillUri;
    std::uint64_t prefillUriSeq = 0;
    bool isSyncingTrackers = false;
    std::string trackerSyncStatus;
    EngineUpdateStatus engineUpdateStatus = EngineUpdateStatus::Idle;
    std::string engineUpdateMessage;
    std::string engineUpdateVersion;
};

export [[nodiscard]] const motrix::domain::DownloadTaskView*
FindTaskByGid(const AppStateSnapshot& state, std::string_view gid) noexcept;

}  // namespace motrix::app
