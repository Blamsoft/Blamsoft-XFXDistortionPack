//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
#define AUDIO_IN_L 0
#define AUDIO_IN_R 1
#define AUDIO_OUT_L 0
#define AUDIO_OUT_R 1
#define ONOFFBYPASS_MIN 0
#define ONOFFBYPASS_MAX 2
#define ONOFFBYPASS_OFF 0
#define ONOFFBYPASS_ON 1
#define ONOFFBYPASS_BYPASS 2
#define MODEL_MIN 0
#define MODEL_MAX 3
#define MODEL_A 0
#define MODEL_B 1
#define MODEL_C 2
#define MODEL_D 3
#define BASS_BOOST_MIN 0
#define BASS_BOOST_MAX 1
#define BASS_BOOST_OFF 0
#define BASS_BOOST_ON 1
#define DIST_MAX 11
#define MIX_MAX 11
#define LEVEL_MAX 11
#define TONE_MIN 0
#define TONE_MAX 1
#define TONE_OFF 0
#define TONE_ON 1
#define BASS_MIN -11
#define BASS_MAX 11
#define MID_MIN -11
#define MID_MAX 11
#define TREBLE_MIN -11
#define TREBLE_MAX 11
#define QUALITY_MIN 0
#define QUALITY_MAX 3
#define QUALITY_SUPERSAVER 0
#define QUALITY_CONSERVATIVE 1
#define QUALITY_NORMAL 2
#define QUALITY_SPLURGE 3

namespace XFXTube {

class data_t {
private:
    int counter;
public:
    std::string plugin_path;
    // environment
    int master_tune;
    double master_tune_value;
    int system_sample_rate;
    // transport
    double tempo;
    // custom_properties
    int onoffbypass;
    int model;
    int bass_boost;
    double dist;
    double mix;
    double level;
    int tone;
    double bass;
    double mid;
    double treble;
    int quality;
    // connections
    bool audio_in_l_connected;
    bool audio_in_r_connected;
    bool audio_out_l_connected;
    bool audio_out_r_connected;
    bool cv_in_dist_connected;
    bool cv_in_level_connected;
    bool cv_in_mix_connected;
    // cv in values
    double cv_in_dist_value;
    double cv_in_level_value;
    double cv_in_mix_value;
    // processed values
    double dist_with_cv_filtered;
    double dist_with_cv_value;
    double mix_with_cv_filtered;
    double mix_with_cv_value;
    double level_with_cv_filtered;
    double level_with_cv_value;
    double bass_filtered;
    double bass_value;
    double mid_filtered;
    double mid_value;
    double treble_filtered;
    double treble_value;
    double dist_with_cv;
    double level_with_cv;
    double mix_with_cv;
    // constructor
    data_t(void) :
        counter(0),
        // environment
        master_tune(0),
        master_tune_value(0.0),
        system_sample_rate(44100),
        // transport
        tempo(128.0),
        // custom_properties
        onoffbypass(0),
        model(0),
        bass_boost(0),
        dist(0.0),
        mix(0.0),
        level(0.0),
        tone(0),
        bass(0.0),
        mid(0.0),
        treble(0.0),
        quality(0),
        // connections
        audio_in_l_connected(false),
        audio_in_r_connected(false),
        audio_out_l_connected(false),
        audio_out_r_connected(false),
        cv_in_dist_connected(false),
        cv_in_level_connected(false),
        cv_in_mix_connected(false),
        // cv in values
        cv_in_dist_value(0.0),
        cv_in_level_value(0.0),
        cv_in_mix_value(0.0),
        // processed values
        dist_with_cv_filtered(0.0),
        dist_with_cv_value(0.0),
        mix_with_cv_filtered(0.0),
        mix_with_cv_value(0.0),
        level_with_cv_filtered(0.0),
        level_with_cv_value(0.0),
        bass_filtered(0.0),
        bass_value(0.0),
        mid_filtered(0.0),
        mid_value(0.0),
        treble_filtered(0.0),
        treble_value(0.0),
        dist_with_cv(0.0),
        level_with_cv(0.0),
        mix_with_cv(0.0)
    {}
    // copy
    void copy(data_t *newData) {
        master_tune = newData->master_tune;
        master_tune_value = newData->master_tune_value;
        system_sample_rate = newData->system_sample_rate;
        tempo = newData->tempo;
        onoffbypass = newData->onoffbypass;
        model = newData->model;
        bass_boost = newData->bass_boost;
        dist = newData->dist;
        mix = newData->mix;
        level = newData->level;
        tone = newData->tone;
        bass = newData->bass;
        mid = newData->mid;
        treble = newData->treble;
        quality = newData->quality;
        audio_in_l_connected = newData->audio_in_l_connected;
        audio_in_r_connected = newData->audio_in_r_connected;
        audio_out_l_connected = newData->audio_out_l_connected;
        audio_out_r_connected = newData->audio_out_r_connected;
        cv_in_dist_connected = newData->cv_in_dist_connected;
        cv_in_level_connected = newData->cv_in_level_connected;
        cv_in_mix_connected = newData->cv_in_mix_connected;
        cv_in_dist_value = newData->cv_in_dist_value;
        cv_in_level_value = newData->cv_in_level_value;
        cv_in_mix_value = newData->cv_in_mix_value;
        dist_with_cv_filtered = newData->dist_with_cv_filtered;
        dist_with_cv_value = newData->dist_with_cv_value;
        mix_with_cv_filtered = newData->mix_with_cv_filtered;
        mix_with_cv_value = newData->mix_with_cv_value;
        level_with_cv_filtered = newData->level_with_cv_filtered;
        level_with_cv_value = newData->level_with_cv_value;
        bass_filtered = newData->bass_filtered;
        bass_value = newData->bass_value;
        mid_filtered = newData->mid_filtered;
        mid_value = newData->mid_value;
        treble_filtered = newData->treble_filtered;
        treble_value = newData->treble_value;
        dist_with_cv = newData->dist_with_cv;
        level_with_cv = newData->level_with_cv;
        mix_with_cv = newData->mix_with_cv;
    }
    // tick
    void tick(int divider) {
        if (counter == 0) {
            counter = divider;
            counter--;
        }
        else {
            counter--;
            return;
        }
        // Calculate filtered properties and ranged values
        dist_with_cv_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*dist_with_cv + (1.0 - 0.01*44100.0/(double)system_sample_rate)*dist_with_cv_filtered);
        mix_with_cv_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*mix_with_cv + (1.0 - 0.01*44100.0/(double)system_sample_rate)*mix_with_cv_filtered);
        level_with_cv_filtered = (double)((0.01*44100.0/(double)system_sample_rate)*level_with_cv + (1.0 - 0.01*44100.0/(double)system_sample_rate)*level_with_cv_filtered);
        bass_filtered = (double)((0.005*44100.0/(double)system_sample_rate)*bass + (1.0 - 0.005*44100.0/(double)system_sample_rate)*bass_filtered);
        mid_filtered = (double)((0.005*44100.0/(double)system_sample_rate)*mid + (1.0 - 0.005*44100.0/(double)system_sample_rate)*mid_filtered);
        treble_filtered = (double)((0.005*44100.0/(double)system_sample_rate)*treble + (1.0 - 0.005*44100.0/(double)system_sample_rate)*treble_filtered);
        dist_with_cv_value = (double)(0 + 11*dist_with_cv_filtered);
        mix_with_cv_value = (double)(0 + 11*mix_with_cv_filtered);
        level_with_cv_value = (double)(0 + 11*level_with_cv_filtered);
        bass_value = (double)(-11 + 22*bass_filtered);
        mid_value = (double)(-11 + 22*mid_filtered);
        treble_value = (double)(-11 + 22*treble_filtered);
    }
};

}
