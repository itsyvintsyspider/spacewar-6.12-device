// Plays raw int8 24 kHz samples through the haptics FF custom FIFO path
#include <fcntl.h>
#include <linux/input.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <vector>

struct CustomFifo {
    uint32_t idx;
    uint32_t length;
    uint32_t play_rate_hz;
    uint8_t* data;
};

static int findNode() {
    char path[64], name[64];
    for (int i = 0; i < 32; i++) {
        snprintf(path, sizeof(path), "/dev/input/event%d", i);
        int fd = open(path, O_RDWR);
        if (fd < 0) continue;
        memset(name, 0, sizeof(name));
        ioctl(fd, EVIOCGNAME(sizeof(name) - 1), name);
        if (!strcmp(name, "qcom-hv-haptics")) return fd;
        close(fd);
    }
    return -1;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: vibtest file.s8 [repeat] [gap_ms]\n");
        return 1;
    }
    FILE* f = fopen(argv[1], "rb");
    if (!f) return 2;
    std::vector<uint8_t> buf;
    uint8_t tmp[4096];
    size_t n;
    while ((n = fread(tmp, 1, sizeof(tmp), f)) > 0) buf.insert(buf.end(), tmp, tmp + n);
    fclose(f);
    while (buf.size() % 4) buf.push_back(0);
    int repeat = argc > 2 ? atoi(argv[2]) : 1;
    int gap = argc > 3 ? atoi(argv[3]) : 500;

    int fd = findNode();
    if (fd < 0) {
        fprintf(stderr, "no haptics node\n");
        return 3;
    }
    struct input_event gain = {};
    gain.type = EV_FF;
    gain.code = FF_GAIN;
    gain.value = 0x7fff;
    write(fd, &gain, sizeof(gain));

    for (int r = 0; r < repeat; r++) {
        CustomFifo cf = {0, (uint32_t)buf.size(), 24000, buf.data()};
        struct ff_effect e = {};
        e.type = FF_PERIODIC;
        e.id = -1;
        e.u.periodic.waveform = FF_CUSTOM;
        e.u.periodic.magnitude = 0x7fff;
        e.u.periodic.custom_len = sizeof(cf);
        e.u.periodic.custom_data = (int16_t*)&cf;
        if (ioctl(fd, EVIOCSFF, &e) < 0) {
            perror("EVIOCSFF");
            return 4;
        }
        struct input_event p = {};
        p.type = EV_FF;
        p.code = e.id;
        p.value = 1;
        write(fd, &p, sizeof(p));
        usleep(((uint64_t)buf.size() * 1000000 / 24000) + 20000);
        ioctl(fd, EVIOCRMFF, e.id);
        usleep(gap * 1000);
    }
    close(fd);
    return 0;
}
