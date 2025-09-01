#ifndef _TIMER_H_
#define _TIMER_H_

#include "main.h"

class Timer {

    public:

        static Timer& Instance() {
            static Timer sInstance;
            return sInstance;
        }

    private:

        Uint64 mStartTicks;

        Uint64 mElapsedTicks;

        float mDeltaTime;

        float mTimeScale;

    public: 

        void Reset();

        void TimeScale(float t = 1.0f);

        float DeltaTime();

        float TimeScale();

        void Update();

    private:

        Timer();

        ~Timer();

};

#endif