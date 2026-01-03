#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    std::string title = track.get_title();

    if(cache.contains(title)){
        cache.get(title);
        return 1;
    }

    AudioTrack *new_copy = track.clone().release();

    if(!new_copy){
        std::cout << "[ERROR] Track: \"" << title << "\" failed to clone" << std::endl;
        return 0;
    }
    
    new_copy -> load();
    new_copy -> analyze_beatgrid();
    PointerWrapper <AudioTrack> new_copy_wrapped(new_copy);
    bool was_evicted = cache.put(std::move(new_copy_wrapped));

    if(was_evicted)
        return -1;
        
    return 0;
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}
//implemented
void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    return cache.get(track_title);
}
