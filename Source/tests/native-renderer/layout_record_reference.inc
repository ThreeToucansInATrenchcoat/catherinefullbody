    if (blob) {
        static const bool reuse93 = [] { const char* e = std::getenv("CATHERINE_PARALLEL93"); return !(e && e[0] == '0'); }();
        auto& blobs = cb->recording->blobs;
        auto* p = static_cast<const uint8_t*>(blob);
        const uint32_t op = uint32_t(cmd.op);
        auto append_blob = [&] {
            const uint32_t index = uint32_t(cb->blob_count++);
            if (index < blobs.size()) blobs[index].assign(p, p + size);
            else blobs.emplace_back(p, p + size);
            return index;
        };
        if (reuse93 && op < 64) {
            if (cb->memo93_list != cb->recording.get()) {
                cb->memo93_list = cb->recording.get();
                std::fill(std::begin(cb->memo93), std::end(cb->memo93), UINT32_MAX);
            }
            const uint32_t last = cb->memo93[op];
            if (last < cb->blob_count && blobs[last].size() == size && (size == 0 || std::memcmp(blobs[last].data(), p, size) == 0)) {
                cmd.blob = last;
            } else {
                cmd.blob = cb->memo93[op] = append_blob();
            }
        } else {
            cmd.blob = append_blob();
        }
    }
