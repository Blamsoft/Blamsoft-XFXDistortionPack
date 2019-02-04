//------------------------------------------------------------------------
//  XFX Distortion Pack
//  Copyright (C) 2019  Blamsoft, Inc.
//------------------------------------------------------------------------
namespace XFXOverdrive {

class outputs_t {
public:
    // custom_properties
    double check_led;
    // cv out values
    // constructor
    outputs_t(void) :
        check_led(0.0)
    {}
    // copy
    void copy(outputs_t *newData) {
        check_led = newData->check_led;
    }
};

}
