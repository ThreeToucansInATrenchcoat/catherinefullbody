#pragma once

static inline unsigned catherine_movie_voice_track(unsigned japanese, unsigned voice,
                                                   unsigned tracks) {
    if (!japanese || tracks < 2) return 0;
    if (voice >= 14) voice = 0;
    // Japanese/Asian movies contain A-N directly. Western movies prepend
    // the English mix as track 0, followed by those same fourteen voices.
    if (tracks == 14) return voice;
    const unsigned track = tracks < 3 ? 1 : voice + 1;
    return track < tracks ? track : 0;
}
