#pragma once

#include <QWidget>

#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>

class AssetPreview final : public QWidget {
public:
    explicit AssetPreview(QWidget *parent = nullptr);
    ~AssetPreview() override;

    void setAsset(std::filesystem::path archivePath, std::string memberName, std::string fourcc);
    void setTexture(const std::uint8_t *rgba, int width, int height, int mipLevels);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

#if defined(_WIN32)
#define EOD_ASSET_PREVIEW_EXPORT __declspec(dllexport)
#else
#define EOD_ASSET_PREVIEW_EXPORT __attribute__((visibility("default")))
#endif

extern "C" {

// Call on the Qt GUI thread. The widget is owned by its Qt parent.
EOD_ASSET_PREVIEW_EXPORT QWidget *eod_create_asset_preview(QWidget *parent) noexcept;

// RGBA8 pixels are copied before returning. A null buffer clears the preview.
EOD_ASSET_PREVIEW_EXPORT void eod_preview_texture(QWidget *preview, const std::uint8_t *rgba,
                                                 int width, int height, int mipLevels) noexcept;

// Strings are UTF-8 and copied before returning. An empty member clears the preview.
EOD_ASSET_PREVIEW_EXPORT void eod_preview_asset(QWidget *preview, const char *archivePath,
                                               const char *memberName, const char *fourcc) noexcept;

}
