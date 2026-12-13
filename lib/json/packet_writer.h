#ifndef PACKET_WRITER_H
#define PACKET_WRITER_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>   

//=============================================================================*
// Fixed Buffer Packet Writer
//=============================================================================*

class PacketWriter { 
    public: 
        PacketWriter(char* buffer, size_t capacity)
        : buf_(buffer), cap_(capacity){

            if(buf_ == nullptr || cap_ == 0){
                overflow_ = true; 
            }
            else {
                buf_[0] = '\0';
            }
        }

    
        // Begin a JSON telemetry packet.
        void begin(const char* type){
            raw("{\"t\":\"%s\"", type); 
                
        }

        // End a JSON telemetry packet. 
        void end(){
            raw("}");
        }

        // Add an unsigned interger
        void add_u(const char* id, uint32_t value){
            raw(",\"%s\":%lu", id, (unsigned long)value); 
        }

        // Add an signed interger
        void add_i(const char* id, int32_t value) {
            raw(",\"%s\":%ld", id, (long)value);
        }

        // Add a floating-point value 
        void add_f(const char* id, float value, uint8_t decimals){

            if(!isfinite(value)){
                raw(",\"%s\":null", id); 
                return; 
            }

            raw(",\"%s\":%.*f", id, (int)decimals, (double)value); 
        }

        // Write formatted text into the buffer.
        void raw(const char* format, ...)
            __attribute__((format(printf, 2, 3))) {

            if (overflow_) {
                return;
            }

            va_list args;
            va_start(args, format);

            int written = vsnprintf(
                buf_ + len_,
                cap_ - len_,
                format,
                args
            );

            va_end(args);

            if (written < 0 || (size_t)written >= cap_ - len_) {
                overflow_ = true;
                return;
            }

            len_ += (size_t)written;
        }

        // Check whether the packet was written successfully.
        bool ok() const { 
            return !overflow_; 
        }

        // Return the current packet length.
        size_t length() const { 
            return len_; 
        }
    

    private: 

        char* buf_;
        size_t cap_; 
        size_t len_ = 0;
        bool overflow_ = false; 
    
};



#endif