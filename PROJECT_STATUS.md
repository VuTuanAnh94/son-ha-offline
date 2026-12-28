# TRẠNG THÁI DỰ ÁN: SƠN HÀ OFFLINE (JX1 ANDROID OFFLINE)
- **Repository GitHub:** https://github.com
- **Tên ứng dụng:** Sơn Hà Offline (`Son Ha Offline`)
- **Package Name / Application ID:** `com.sonha.offline`
- **Tên tệp APK xuất ra:** `SonHaOffline-debug.apk`
- **Nền tảng:** Cocos2d-x 3.17.2 (C++11, Lua runtime nội bộ) + Android (Gradle 8.7, AGP 8.5.0, NDK 25.2.9519653, CMake 3.30.5, SDK Platform 34).
- **Kiến trúc hỗ trợ (ABI):** Tối ưu còn `arm64-v8a`, `armeabi-v7a`; bỏ `x86` khỏi APK để giảm dung lượng.
- **Công cụ phát triển:** VS Code + PowerShell + GitHub Copilot (AI mặc định của VS Code).

## CẬP NHẬT NGÀY 28/12/2026
4. **APK build nhẹ đã hoàn tất:**
   - Đã build thành công `SonHaOffline-debug.apk` bằng JDK 17, arm64-v8a/armeabi-v7a và cấu hình worker thấp.
   - APK đầu ra kích thước 79,157,259 bytes (~75.49MB).
   - Bản desktop: `SonHaOffline_2026-12-28_20-58-00.apk`.
   - Đã tạo GitHub Release: https://github.com/VuTuanAnh94/son-ha-offline/releases/tag/v2026-12-28-2058-00
   - Sửa compile lỗi thừa `delete[] zipFileData` trong `ZipArchive.cpp` sau khi chuyển sang mở ZIP trực tiếp bằng `unzOpen`.

1. **Khôi phục môi trường phát triển:**
   - Đã khôi phục môi trường làm việc trên **VS Code + PowerShell**.
   - Đã cài đặt **JDK 17 LTS** và cố định `org.gradle.java.home=C:/Program Files/Eclipse Adoptium/jdk-17.0.21.10002-hotspot` trong `proj.android/gradle.properties`, khắc phục lỗi Java 25 với class file major version 69.
2. **Cấu hình chống tràn RAM và tối ưu dung lượng APK (~40–59MB):**
   - Giới hạn Gradle ở `-Xmx1536m`, `org.gradle.workers.max=2`, `org.gradle.parallel=false`.
   - CMake dùng `CMAKE_JOB_POOLS=compile=1` và `CMAKE_JOB_POOL_COMPILE=compile` để giới hạn biên dịch C++.
   - Tắt debug symbols bằng `cppFlags "-g0"`; giới hạn ABI ở `armeabi-v7a:arm64-v8a`.
   - Lọc task `merge*Assets` để chỉ giữ thư mục `shaders` và `fonts` trong APK.
   - Cập nhật `.vscode/settings.json` loại trừ `.cxx`, thư mục build và `Resources` khỏi file watcher/search; dùng IntelliSense engine `Tag Parser`.
   - Đã cố định JDK 17 LTS bằng `org.gradle.java.home`, tránh dùng Java 25 class file major version 69.
   - Trên giả lập/thiết bị Android, phạm vi APK chỉ giới hạn native ABI `armeabi-v7a` và `arm64-v8a`; tài nguyên nặng `.pak`, `.zip`, âm thanh và dữ liệu bản đồ không đóng gói trực tiếp trong APK.
3. **Đã vá đầy đủ 7 file C++ chống crash SIGSEGV trên toàn luồng khởi động → đăng nhập → chọn server → chọn nhân vật:**
   - `AppDelegate.cpp`: chuẩn hóa `externalFilesRoot` sang dấu `/`, ưu tiên thư mục `/storage/emulated/0/Android/data/com.sonha.offline/files/`; fallback sang `FileUtils::getInstance()->getWritablePath()` khi JNI không trả đường dẫn. Gọi `FileUtils::addSearchPath(externalFilesRoot, true)` để tài nguyên ngoài được tìm trước `assets/`, kiểm tra `package.ini`/thư mục `data`, tìm `data.zip` và hiển thị thông báo giải nén/hướng dẫn chép dữ liệu thay vì vào PAK rỗng.
   - `KPakList.cpp`: khi `Open(...)` không load được PAK hoặc không có PAK hợp lệ, gán `g_pPakList = nullptr`, không để pointer trỏ tới danh sách PAK rỗng. Bổ sung guard tại `ElemFileRead`, `GetSprHeader`, `GetSprFrame` và `pGetFilePath`.
   - `KPakFile.cpp`: bổ sung guard cho PAK pointer, buffer đọc và các hàm truy xuất PAK; khi PAK chưa mở hoặc rỗng, trả về false/0 thay vì dereference con trỏ không hợp lệ.
   - `Klogin_f_VN.cpp`: thêm cờ khóa chống bấm nút đăng nhập liên tục, giữ luồng callback chỉ chuyển server một lần và chuyển các biến cache ID trong màn hình này sang `uint32_t`.
   - `KloginVN.cpp`: guard `bgSprite != nullptr` trước `setPosition()`, `getTextureRect()` và `setScale()` tại vùng nền login; khi thiếu ảnh trong PAK lẫn `login_bg.png`, tạo nền dự phòng `LayerColor::create(Color4B(20, 20, 30, 255))`; thêm khóa chống gửi `c2s_login` liên tục.
   - `KuiSelserverVN.cpp`: thêm cờ `_g_serverSelectionInProgress` để khóa thao tác chọn server nhiều lần tới `127.0.0.1:56722`, tránh tạo socket/callback trùng lặp.
   - `KuiSelPlayerVN.cpp`: guard `bgSprite != nullptr` trước mọi thao tác với `transence.png` trong `onSuccess()`; kiểm tra kích thước texture trước scale; khi thiếu ảnh chuyển cảnh, tạo nền đen `LayerColor::create(Color4B(0, 0, 0, 255))` rồi mới chuyển sang `KTranSence::scene()`.
4. **Cấu trúc dữ liệu gốc đã được khôi phục và thống nhất:**
   - Không tạo thư mục `sonhaoffline/data/` mới; dữ liệu PAK giữ đúng vị trí nguồn tại [Resources/data/](/e:/sonhaoffline/Resources/data).
   - [Resources/package.ini](/e:/sonhaoffline/Resources/package.ini) và các manifest package được giữ nguyên trong [Resources/](/e:/sonhaoffline/Resources).
   - [Resources/data/paklist.ini](/e:/sonhaoffline/Resources/data/paklist.ini) và [Resources/data/musiclist.txt](/e:/sonhaoffline/Resources/data/musiclist.txt) nằm cạnh các PAK như cấu trúc nguồn ban đầu.
   - Các file PAK nặng không được commit trực tiếp vào Git; dữ liệu phát hành nên được chia thành gói ZIP/part hoặc lưu bằng GitHub Releases/LFS thay vì đặt bản sao trùng tại thư mục gốc `sonhaoffline/data`.
   - Đã push hoàn tất 68 chunk PAK của 40 PAK nguồn thành 34 batch commit lên nhánh `main`; remote cuối cùng đang ở commit `df35f49`.
   - Các chunk nằm trong [Resources/data-split/](/e:/sonhaoffline/Resources/data-split), có manifest SHA-256 và script [reassemble-data.ps1](/e:/sonhaoffline/Resources/data-split/reassemble-data.ps1) để ghép lại tại thư mục `Resources/data/`.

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

## CẤU TRÚC DỮ LIỆU RỜI `data.zip`
Đường dẫn triển khai chuẩn trên Android là:

- `/sdcard/Android/data/com.sonha.offline/files/` hoặc `/storage/emulated/0/Android/data/com.sonha.offline/files/`
- Sau khi giải nén thành công, `package.ini` phải nằm ngay thư mục gốc của external files.
- Một bản sao manifest nên tồn tại tại `data/package.ini`.
- Toàn bộ file `.pak` và dữ liệu game phải nằm trong thư mục `data/`.
- Dữ liệu PAK phải giữ nguyên chữ hoa/chữ thường tên thư mục và tên file, phù hợp filesystem Android; ví dụ `Shaders/`, `fonts/`, `ui/`, `data/`, `setting.pak`.
- Không chép nguyên thư mục `Resources/` bên máy Windows vào APK; APK chỉ đóng gói tối thiểu `shaders` và `fonts`, còn PAK/UI/data nặng được nạp rời.
- `AppDelegate.cpp` kiểm tra `package.ini` và thư mục `data`, tìm `data.zip` ở external files, `/sdcard/Download/SonHaOffline/data.zip` hoặc assets, sau đó giải nén bằng `ZipArchive` hoặc hiển thị hướng dẫn chép dữ liệu rõ ràng.
- Nếu ZIP chứa thư mục cha thừa, cần bỏ thư mục cha đó hoặc cấu hình giải nén sao cho kết quả cuối là `.../files/package.ini`, `.../files/data/package.ini` và `.../files/data/*.pak`.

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

## 3. KẾ HOẠCH NGÀY MAI
1. **Hoàn tất build APK trong PowerShell độc lập:**
   - Chạy lệnh sau trong thư mục `proj.android`:
     `.\gradlew :projectdebug:assembleDebug --max-workers=2 --no-daemon --console=plain`
   - Gói nốt 7 file C++ đã vá: `AppDelegate.cpp`, `KPakList.cpp`, `KPakFile.cpp`, `Klogin_f_VN.cpp`, `KloginVN.cpp`, `KuiSelserverVN.cpp`, `KuiSelPlayerVN.cpp`.
   - Tận dụng cache `.o/.cpp.o` và CMake cache arm64-v7a/arm64-v8a đã build trước đó; không làm sạch build ngoài ý muốn.
   - Kiểm tra APK đầu ra `proj.android/app/build/outputs/apk/debug/SonHaOffline-debug.apk`, mục tiêu dung lượng khoảng 40–59MB.
2. **Cài và test dữ liệu rời trên giả lập Android:**
   - Cài APK bằng ADB/Android Studio sau khi build arm64-v8a hoàn tất.
   - Đẩy `data.zip` vào `/sdcard/Android/data/com.sonha.offline/files/` hoặc `/sdcard/Download/SonHaOffline/data.zip`.
   - Giải nén sao cho `package.ini`, `data/package.ini` và thư mục `data/*.pak` nằm đúng cấu trúc nêu ở mục cấu trúc `data.zip`.
   - Kiểm tra file SQLite `/storage/emulated/0/Download/SonHaOffline/offline_save.db`; nếu Android SDK 34 không cấp quyền external storage, xác nhận fallback `<app writable>/offline_save.db`.
   - Theo dõi `adb logcat` cho SIGSEGV, JNI external files, mở PAK/package, kết nối `127.0.0.1:56722`, gửi `c2s_login`, chọn nhân vật và chuyển `KTranSenceVN`/bản đồ chính.
3. **Chỉ triển khai World Bots và Đồng Hành sau khi map ổn định:**
   - Thêm `worldTickLoop` chu kỳ 500ms vào Embedded Server và bảo vệ gửi socket bằng `std::mutex`.
   - Tạo bảng `world_bots` trong SQLite, phân bố 100 Bot theo bản đồ và vị trí, giữ dữ liệu tên/môn phái/ngũ hành/cấp độ/AI.
   - Bổ sung truy vấn AOI và giới hạn packet hiển thị 15–20 Bot quanh nhân vật.
   - Kích hoạt đồng bộ `companion_bots` sau `CLIENT_SYNC_END`, giữ bot đi theo, buff hỗ trợ và đánh quái/boss theo trạng thái active.

## 4. HƯỚNG DẪN KHÔI PHỤC MÔI TRƯỜNG KHI CHUYỂN SANG MÁY QUÁN NET KHÁC
1. Cài **Git**, **VS Code**, **Java JDK 17** (bật `Set JAVA_HOME variable`) và **Android Studio** (cài `Android SDK Platform 34`, `NDK 25.2.9519653`, `CMake 3.30.5`).
2. Clone dự án từ GitHub:
   `git clone https://github.com`
3. Tạo file `proj.android/local.properties` chứa đường dẫn SDK:
   `sdk.dir=C\:\\Users\\<User>\\AppData\\Local\\Android\\Sdk`
4. Mở VS Code, đăng nhập lại tài khoản GitHub để dùng **GitHub Copilot** mặc định và yêu cầu: *"Đọc file PROJECT_STATUS.md để tiếp tục phát triển dự án."*
