# TRẠNG THÁI DỰ ÁN: SƠN HÀ OFFLINE (JX1 ANDROID OFFLINE)
- **Repository GitHub:** https://github.com/VuTuanAnh94/son-ha-offline.git
- **Nền tảng:** Cocos2d-x 3.17.2 (C++11, Lua runtime nội bộ) + Android (Gradle 8.7, AGP 8.5.0, NDK 25.2.9519653, CMake 3.30.5, SDK Platform 34).
- **Kiến trúc hỗ trợ (ABI):** Giữ nguyên đầy đủ `arm64-v8a`, `armeabi-v7a`, `x86` để cài mượt trên cả điện thoại đời mới, thiết bị cấu hình yếu 32-bit và trình giả lập PC.
- **Công cụ phát triển:** VS Code + GitHub Copilot (AI mặc định của VS Code).

---

## 1. CÁC MODULE ĐÃ HOÀN THÀNH & BIÊN DỊCH THÀNH CÔNG
1. **Cơ sở dữ liệu SQLite (`Classes/offline_db/`):**
   - Tích hợp **SQLite 3.46.1** (`sqlite3.c`, `sqlite3.h`) vào `CMakeLists.txt`.
   - Xây dựng `OfflineDBManager.h` & `OfflineDBManager.cpp`:
     - Tạo/mở CSDL `offline_save.db` tại `FileUtils::getInstance()->getWritablePath()`.
     - Đã tạo sẵn cấu trúc các bảng: `accounts`, `characters`, `character_items`, `character_skills`, `character_tasks` (và khung bảng `companion_bots` dự phòng cho tính năng Đồng Hành sau này).
     - Hỗ trợ CRUD tài khoản, danh sách nhân vật, chi tiết nhân vật, trang bị, kỹ năng và nhiệm vụ.
2. **Xuất / Nhập file lưu trữ không cần Root (`Classes/offline_db/SaveTransferBridge.*` & `AppActivity.java`):**
   - `exportSaveFile()` / `importSaveFile()`: Nén `zlib`, gắn header chữ ký `SONHA_SAV_V1`, kiểm tra toàn vẹn `CRC32`, `PRAGMA quick_check` và tự sao lưu `.db.bak` trước khi khôi phục.
   - Cầu nối JNI + Storage Access Framework (`ACTION_CREATE_DOCUMENT`, `ACTION_OPEN_DOCUMENT`) trong `AppActivity.java` cho phép xuất/nhập file `.sav` qua trình quản lý file Android mà không cần quyền Root.
   - Đã gắn 2 nút **Xuất Save** và **Nhập Save** tại màn hình đăng nhập `Classes/vn/gameui/KloginVN.cpp`.
3. **Embedded Offline Server (`Classes/offline_server/OfflineServer.*`):**
   - Khởi động tự động trong `Classes/AppDelegate.cpp` trên luồng riêng (`std::thread`).
   - Đã bổ sung `KbugInfo.h`, xử lý trùng tên hàm `bind(...)` và định nghĩa tương thích Android NDK.
   - Mở socket TCP lắng nghe cục bộ tại **`127.0.0.1:56722`**, hỗ trợ header frame 2 byte, handshake cipher `CIPHER_PROTOCOL_TYPE = 0x20` và mã hóa/giải mã `KSG_DecodeEncode`.
   - Đã xử lý luồng đăng nhập & vào game cơ bản: `c2s_login` / `c2s_accountlogin`, `c2s_newplayer` / `c2s_roleserver_createroleinfo`, `c2s_dbplayerselect`, `c2s_ping` → trả về `s2c_login`, `s2c_syncrolelist`, `s2c_rolenewdelresponse`, `s2c_syncworld` (map 53 Ba Lăng Huyện), `s2c_synccurplayernormal`, `s2c_synccurplayerskill`, `s2c_syncclientend`.
4. **Cấu hình kết nối Client (`Classes/vn/gameui/KuiSelserverVN.cpp`):**
   - Mặc định trỏ thẳng kết nối về `127.0.0.1:56722` (tên hiển thị: **Sơn Hà Offline**), bỏ qua bước kiểm tra phiên bản và tải danh sách máy chủ từ internet.
5. **Biên dịch C++ (`libMyGame.so`):**
   - Đã compile và link thành công toàn bộ 774 target C++ sang thư viện `libMyGame.so`.

---

## 2. VIỆC CẦN LÀM TIẾP THEO (CHƯA TRIỂN KHAI)
1. **Kiểm thử APK Debug trên điện thoại / giả lập:**
   - Cài tệp `proj.android/app/build/outputs/apk/debug/app-debug.apk`, test tạo tài khoản, tạo nhân vật vào Ba Lăng Huyện và test tính năng Xuất/Nhập file `.sav`.
2. **Tách gói tài nguyên (~5GB) tải lần đầu:**
   - Lọc trùng lặp giữa thư mục `data/` và `Resources/data/` (chứa các file `.pak` như `setting.pak`, `script.pak`, `maps.pak`...).
   - Chia nhỏ tài nguyên thành các gói `.zip` dưới 2GB (lưu trên GitHub Releases) và cấu hình `KUpdateLayerVN.cpp` tải tuần tự (tải → giải nén → xóa file zip tạm) ở lần chạy đầu tiên để APK cài đặt nhẹ dưới 50MB.
3. **Mở rộng logic Gameplay trong `OfflineServer.cpp`:**
   - Xử lý di chuyển (`c2s_npcwalk`, `c2s_npcrun`) và tự động lưu tọa độ/trạng thái xuống SQLite.
   - Đọc dữ liệu quái vật/vật phẩm từ `setting.pak` (`KNpcTemplate`, `KItemGenerator`), xử lý đánh quái (`c2s_npcskill`), tính sát thương, cộng kinh nghiệm, lên cấp và rớt đồ (`s2c_objadd`).
   - Xây dựng hệ thống **Đồng Hành (Companion Bot)** từ đầu (UI chiêu mộ, AI tự đánh/buff, lưu vào bảng `companion_bots`).

---

## 3. HƯỚNG DẪN KHÔI PHỤC MÔI TRƯỜNG KHI CHUYỂN SANG MÁY QUÁN NET KHÁC
1. Cài **Git**, **VS Code**, **Java JDK 17** (bật `Set JAVA_HOME variable`) và **Android Studio** (cài `Android SDK Platform 34`, `NDK 25.2.9519653`, `CMake 3.30.5`).
2. Clone dự án từ GitHub:
   `git clone https://github.com/VuTuanAnh94/son-ha-offline.git`
3. Tạo file `proj.android/local.properties` chứa đường dẫn SDK:
   `sdk.dir=C\:\\Users\\<User>\\AppData\\Local\\Android\\Sdk`
4. Mở VS Code, đăng nhập lại tài khoản GitHub để dùng **GitHub Copilot** mặc định và yêu cầu: *"Đọc file PROJECT_STATUS.md để tiếp tục phát triển dự án."*
### Thiết kế hệ thống 100 World Bots & Chiêu mộ Đồng Hành (Sẽ triển khai)
- **Dữ liệu (`world_bots` trong SQLite):** Khởi tạo sẵn 100 bot tên tiếng Việt không dấu ngẫu nhiên (ghép từ điển họ/tên/số), đủ 10 môn phái và 5 hệ ngũ hành, tự động tịnh tiến cấp độ theo người chơi.
- **Phân bổ & Tối ưu hiệu năng (AOI):**
  - Rải 100 bot tại các thành thị (đứng bày bán, chạy quanh NPC), bãi luyện công và chiến trường Tống Kim.
  - Server nội bộ lọc theo bán kính tầm nhìn (AOI), chỉ gửi gói tin `s2c_syncplayer` cho tối đa 15–20 bot gần người chơi nhất để đảm bảo mượt mà trên thiết bị cấu hình yếu.
- **Cơ chế Chiêu mộ Đồng Hành:** Người chơi có thể chiêu mộ tối đa 3–4 bot từ danh sách 100 bot (bằng Vạn/Xu) để đi theo tổ đội qua mọi bản đồ, tự động buff hỗ trợ và đánh quái/boss cùng người chơi.
