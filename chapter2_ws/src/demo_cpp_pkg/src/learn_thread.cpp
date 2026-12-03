#include <iostream>
#include <thread>
#include <chrono>
#include <functional>
#include <vector>
#include <memory>
#include <cpp-httplib/httplib.h>

class Download
{
public:
    using DownloadCallback = std::function<void(const std::string &path, const std::string &result)>;

    void download(const std::string &host, const std::string &path, const DownloadCallback &callback)
    {
        std::cout << "[线程 " << std::this_thread::get_id() << "] 开始下载 " << path << std::endl;

        httplib::Client client(host);
        // 不设超时的话，连不上时会卡很久
        client.set_connection_timeout(5, 0);
        client.set_read_timeout(30, 0);

        auto response = client.Get(path);

        // 关键：把失败原因打印出来，否则永远只会"没有反应"
        if (!response)
        {
            std::cerr << "[失败] " << path << " 请求失败：" << httplib::to_string(response.error())
                      << "（服务端没启动？端口不对？localhost 解析到 IPv6？）" << std::endl;
            return;
        }
        if (response->status != 200)
        {
            std::cerr << "[失败] " << path << " HTTP 状态码 " << response->status
                      << "（文件不存在？路径写错？注意 path 不要带多余空格）" << std::endl;
            return;
        }

        callback(path, response->body);
    }

    void start_download(const std::string &host, const std::string &path, const DownloadCallback &callback)
    {
        // 用 lambda 捕获，比 bind 更直观
        threads_.emplace_back([this, host, path, callback]() { download(host, path, callback); });
    }

    // 析构时等待所有下载线程结束。
    // 原来的 detach() 有两个坑：
    //   1. main 一 return，进程退出，还没跑完的线程直接被杀掉；
    //   2. Download 对象析构后线程仍在使用 this，属于悬空指针（UB）。
    ~Download()
    {
        for (auto &t : threads_)
        {
            if (t.joinable()) t.join();
        }
    }

private:
    std::vector<std::thread> threads_;
};

int main()
{
    Download download;

    auto download_finish_callback = [](const std::string &path, const std::string &result) -> void
    {
        std::cout << "下载完成：" << path << " 共：" << result.length() << " 字，内容为："
                  << result.substr(0, 16) << std::endl;
    };

    download.start_download("http://127.0.0.1:8000", "/novel1.txt", download_finish_callback);
    download.start_download("http://127.0.0.1:8000", "/novel2.txt", download_finish_callback);
    download.start_download("http://127.0.0.1:8000", "/novel3.txt", download_finish_callback);

    // 析构函数里已经 join，不需要再 sleep 10 秒硬等
    return 0;
}
