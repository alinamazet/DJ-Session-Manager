#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}
/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    //Todo: Implement buildLibrary method
    for (AudioTrack* track : library) {
        delete track;
    }
    library.clear();

    for (const auto& info : library_tracks) {
        AudioTrack* new_track = nullptr;

        if (info.type == "MP3") {
            new_track = new MP3Track(
                info.title, 
                info.artists, 
                info.duration_seconds, 
                info.bpm, 
                info.extra_param1, // bitrate
                (info.extra_param2 != 0) // has_tags (int to bool)
            );

        } else if (info.type == "WAV") {
            new_track = new WAVTrack(
                info.title, 
                info.artists, 
                info.duration_seconds, 
                info.bpm, 
                info.extra_param1, // sample_rate
                info.extra_param2  // bit_depth
            );
        }

        if (new_track != nullptr) {
            library.push_back(new_track);
        }
    }

    std::cout << "[INFO] Track library built: " << library.size() << " tracks loaded" << std::endl;
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    return playlist.find_track(track_title);
}

void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {

    std::cout << "[INFO] Loading playlist: " << playlist_name << std::endl;
    playlist = Playlist(playlist_name);

    for (int index : track_indices) {
        int library_index = index - 1;

        if (library_index < 0 || library_index >= static_cast<int>(library.size())) {
            std::cout << "[WARNING] Invalid track index: " << index << std::endl;
            continue;
        }

        AudioTrack* cloned_track = (library[library_index]->clone()).release();

        if (cloned_track == nullptr) {
             std::cout << "[ERROR] Failed to clone track: " << library[library_index]->get_title() << std::endl;
             continue;
        }

        cloned_track->load();
        cloned_track->analyze_beatgrid();

        playlist.add_track(cloned_track);
    }

    std::cout << "[INFO] Playlist loaded: " << playlist_name << " (" << playlist.get_track_count() << " tracks)" << std::endl;

}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    std::vector<std::string> titles;
    std::vector<AudioTrack*> tracks = playlist.getTracks(); 
    
    for (const AudioTrack* track : tracks) {
        if (track) {
            titles.push_back(track->get_title());
        }
    }
    return titles;
}