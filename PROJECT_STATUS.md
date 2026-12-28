# TRẠNG THÁI DỰ ÁN: SƠN HÀ OFFLINE (JX1 ANDROID OFFLINE)
- **Repository GitHub:** https://github.com
- **Tên ứng dụng:** Sơn Hà Offline (`Son Ha Offline`)
- **Package Name / Application ID:** `com.sonha.offline`
- **Tên tệp APK xuất ra:** `SonHaOffline-debug.apk`
- **Nền tảng:** Cocos2d-x 3.17.2 (C++11, Lua runtime nội bộ) + Android (Gradle 8.7, AGP 8.5.0, NDK 25.2.9519653, CMake 3.30.5, SDK Platform 34).
- **Kiến trúc hỗ trợ (ABI):** Tối ưu còn `arm64-v8a`, `armeabi-v7a`; bỏ `x86` khỏi APK để giảm dung lượng.
- **Công cụ phát triển:** VS Code + PowerShell + GitHub Copilot (AI mặc định của VS Code).

## CẬP NHẬT NGÀY 28/12/2026
1. **Khôi phục môi trường phát triển:**
   - Đã khôi phục môi trường làm việc trên **VS Code + PowerShell**.
   - Đã cài đặt **JDK 17 LTS** và cố định `org.gradle.java.home=C:/Program Files/Eclipse Adoptium/jdk-17.0.21.10002-hotspot` trong `proj.android/gradle.properties`, khắc phục lỗi Java 25 với class file major version 69.
2. **Cấu hình chống tràn RAM và tối ưu dung lượng APK (~45MB):**
   - Giới hạn Gradle ở `-Xmx1536m`, `org.gradle.workers.max=2`, `org.gradle.parallel=false`.
   - CMake dùng `CMAKE_JOB_POOLS=compile=1` và `CMAKE_JOB_POOL_COMPILE=compile` để giới hạn biên dịch C++.
   - Tắt debug symbols bằng `cppFlags "-g0"`; giới hạn ABI ở `armeabi-v7a:arm64-v8a`.
   - Lọc task `merge*Assets` để chỉ giữ thư mục `shaders` và `fonts` trong APK.
   - Cập nhật `.vscode/settings.json` loại trừ `.cxx`, thư mục build và `Resources` khỏi file watcher/search; dùng IntelliSense engine `Tag Parser`.
3. **Đã vá crash SIGSEGV cho cụm màn hình đăng nhập:**
   - `KloginVN.cpp`: thêm nền dự phòng `LayerColor::create(Color4B(20, 20, 30, 255))` khi thiếu ảnh nền/PAK, guard `bgSprite != nullptr` trước `setPosition()`, `getTextureRect()` và `setScale()`, đồng thời khóa chống bấm đăng nhập liên tục.
   - `Klogin_f_VN.cpp` và `KuiSelserverVN.cpp`: thêm cờ chống spam nút đăng nhập/chọn server và đổi biến cache ID sang `uint32_t`.
   - `AppDelegate.cpp`: chuẩn hóa `externalFilesRoot` bằng dấu `/`, fallback sang `getWritablePath()` khi JNI rỗng, ưu tiên thư mục ngoài bằng `FileUtils::addSearchPath(...)`, kiểm tra `package.ini`/thư mục `data` và tìm `data.zip` để tự giải nén hoặc hiển thị hướng dẫn chép dữ liệu.
   - `KPakList.cpp` và `KPakFile.cpp`: vô hiệu hóa `g_pPakList = nullptr` khi không mở được PAK; bổ sung guard kiểm tra con trỏ PAK, buffer và dữ liệu trước các thao tác đọc.

---

## 1. CÁC MODULE ĐÃ HOÀN THÀNH
1. **Định danh & Thương hiệu ứng dụng:**
   - Đã đổi toàn bộ `app_name` thành **Sơn Hà Offline**, `applicationId` & `namespace` thành **`com.sonha.offline`**, đồng bộ package `AppActivity.java` và toàn bộ đường dẫn gọi JNI trong C++.
   - Cấu hình `archivesBaseName = "SonHaOffline"` trong `proj.android/app/build.gradle`.
2. **Tách tài nguyên nặng ra khỏi APK & Cấu hình đường dẫn dữ liệu:**
   - Đã loại bỏ việc đóng gói thư mục `Resources/` (4GB+ file `.pak`, bản đồ, âm thanh) vào trong APK để tệp `SonHaOffline-debug.apk` gọn nhẹ (~45–60MB) và build nhanh.
   - Đã xóa các tệp thừa từ server cũ (`Resources/data/jxmobile.apk`, `Resources/data/1index.html`) và thư mục `data/` trùng lặp.
   - Cấu hình `KPakList.cpp` và `AppDelegate.cpp` nạp toàn bộ tài nguyên (`.pak`, `package.ini`, `fonts/`, `ui/`...) từ đường dẫn:
     `/storage/emulated/0/Android/data/com.sonha.offline/files/`
3. **Cơ sở dữ liệu SQLite & Lưu Save công khai không cần Root (`Classes/offline_db/`):**
   - Tích hợp **SQLite 3.46.1** (`sqlite3.c`, `sqlite3.h`) vào `CMakeLists.txt`.
   - `OfflineDBManager`: Lưu trực tiếp tệp dữ liệu nhân vật tại **`/storage/emulated/0/Download/SonHaOffline/offline_save.db`** (tự fallback về `getWritablePath()` nếu chưa có quyền). Người chơi đổi thiết bị chỉ cần copy tệp `offline_save.db` sang thư mục `Download/SonHaOffline/` của máy mới.
   - Đã bổ sung quyền `MANAGE_EXTERNAL_STORAGE` (Android 11+) trong `AndroidManifest.xml` và `AppActivity.java` (có bọc `try-catch` chống crash trên giả lập).
   - Đã hỗ trợ thêm tính năng Xuất/Nhập file `.sav` nén `zlib` + kiểm tra toàn vẹn `CRC32` qua `SaveTransferBridge` và 2 nút bấm trên màn hình `KloginVN.cpp`.
4. **Embedded Offline Server (`Classes/offline_server/OfflineServer.*`):**
   - Khởi động tự động trong `AppDelegate.cpp` trên luồng riêng (`std::thread`), lắng nghe tại **`127.0.0.1:56722`**, hỗ trợ header frame 2 byte, handshake cipher `CIPHER_PROTOCOL_TYPE = 0x20` và mã hóa `KSG_DecodeEncode`.
   - Đã xử lý luồng đăng nhập, tạo nhân vật và vào bản đồ Ba Lăng Huyện (Map 53) qua `c2s_login`, `c2s_newplayer`, `c2s_dbplayerselect`, `c2s_ping`.
   - Bỏ qua kiểm tra phiên bản online trong `KUpdateLayerVN.cpp` và trỏ thẳng kết nối máy chủ `KuiSelserverVN.cpp` về `127.0.0.1:56722`.
   - Kiến trúc server hiện không có world tick loop: socket listen sử dụng `acceptLoop()`, mỗi client được xử lý bằng một `clientLoop()` đọc packet vòng lặp, giải mã và dispatch theo protocol.
   - Sau login thành công, server đồng bộ danh sách nhân vật qua `ROLE_LIST_SYNC` và `TProcessData + RoleBaseInfo`; sau `c2s_dbplayerselect`, server gửi `WORLD_SYNC`, `CURPLAYER_NORMAL_SYNC`, `SKILL_SEND_ALL_SYNC` rồi `CLIENT_SYNC_END`.
   - SQLite `offline_save.db` hiện đã có schema cho `accounts`, `characters`, `character_items`, `character_skills`, `character_tasks` và `companion_bots` trong `OfflineDBManager.cpp`.

---

## 2. VIỆC CẦN LÀM TIẾP THEO (CHƯA TRIỂN KHAI)
1. **Test APK đã tối ưu trên giả lập Android:**
   - Kiểm tra APK debug sau build, dung lượng mục tiêu khoảng **~45MB** và khả năng khởi chạy trên ABI `armeabi-v7a:arm64-v8a`.
   - Kiểm tra tài nguyên `shaders`, `fonts` và luồng nạp tài nguyên `.pak` từ thư mục dữ liệu ứng dụng.
2. **Kiểm thử luồng vào game sau khi giải nén `data.zip`:**
   - Giải nén nội dung bên trong `Resources/` vào `/storage/emulated/0/Android/data/com.sonha.offline/files/` trên giả lập/điện thoại và test đăng nhập, tạo nhân vật, kiểm tra file `/storage/emulated/0/Download/SonHaOffline/offline_save.db`.
3. **Tự động tải gói tài nguyên lần đầu (`KUpdateLayerVN.cpp`):**
   - Chia nhỏ tài nguyên `.pak` thành các gói `.zip` dưới 2GB (lưu trên GitHub Releases) và cấu hình `KUpdateLayerVN.cpp` tải tuần tự (tải → giải nén vào `/Android/data/com.sonha.offline/files/` → xóa file zip tạm) ở lần mở game đầu tiên.
4. **Hoàn thiện world simulation trong `OfflineServer.cpp`:**
   - Bổ sung `worldTickLoop` chu kỳ **500ms** để cập nhật trạng thái world theo tick, đồng bộ danh sách client/NPC/bot và đóng gói gửi socket.
   - Dùng `std::mutex` bảo vệ socket gửi/đóng, dữ liệu SQLite và trạng thái world để tránh race condition giữa `acceptLoop`, `clientLoop` và `worldTickLoop`.
   - Gửi `companion_bots` của nhân vật khi vào bản đồ sau gói `CLIENT_SYNC_END`, đồng thời bổ sung lifecycle: active/inactive, trạng thái đi theo, buff và đánh quái.
5. **Mở rộng logic Gameplay trong `OfflineServer.cpp`:**
   - Xử lý di chuyển (`c2s_npcwalk`, `c2s_npcrun`) và tự động lưu tọa độ/trạng thái xuống `offline_save.db`.
   - Đọc dữ liệu quái vật/vật phẩm từ `setting.pak` (`KNpcTemplate`, `KItemGenerator`), xử lý đánh quái (`c2s_npcskill`), tính sát thương, cộng kinh nghiệm, lên cấp và rớt đồ (`s2c_objadd`).
6. **Xây dựng hệ thống 100 World Bots & Chiêu mộ Đồng Hành:**
   - Bổ sung bảng `world_bots` trong `offline_save.db`, lưu vị trí bản đồ, tọa độ, tên, giới tính, ngũ hành, môn phái, cấp độ và trạng thái AI.
   - Khởi tạo sẵn **100 bot tên tiếng Việt không dấu ngẫu nhiên**, đủ 10 môn phái, 5 hệ ngũ hành, cấp độ tịnh tiến theo người chơi.
   - Phân bổ 100 bot rải đều tại thành thị (bày bán, chạy quanh NPC), bãi luyện công và Tống Kim; áp dụng cơ chế lọc tầm nhìn (**AOI**) chỉ gửi gói tin hiển thị cho tối đa 15–20 bot đứng gần màn hình người chơi để không gây giật lag trên máy yếu.
   - Cho phép người chơi chiêu mộ tối đa 3–4 bot từ danh sách 100 bot (bằng Vạn/Xu) làm **Đồng Hành** đi theo tổ đội qua mọi bản đồ, tự động buff hỗ trợ và đánh quái/boss.

---

## 3. HƯỚNG DẪN KHÔI PHỤC MÔI TRƯỜNG KHI CHUYỂN SANG MÁY QUÁN NET KHÁC
1. Cài **Git**, **VS Code**, **Java JDK 17** (bật `Set JAVA_HOME variable`) và **Android Studio** (cài `Android SDK Platform 34`, `NDK 25.2.9519653`, `CMake 3.30.5`).
2. Clone dự án từ GitHub:
   `git clone https://github.com`
3. Tạo file `proj.android/local.properties` chứa đường dẫn SDK:
   `sdk.dir=C\:\\Users\\<User>\\AppData\\Local\\Android\\Sdk`
4. Mở VS Code, đăng nhập lại tài khoản GitHub để dùng **GitHub Copilot** mặc định và yêu cầu: *"Đọc file PROJECT_STATUS.md để tiếp tục phát triển dự án."*
