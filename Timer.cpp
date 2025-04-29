//#include "Timer.h"
//
//Timer::Timer() : duration(0.0f), timeUp(false)
//{
//}
//
//Timer::~Timer()
//{
//}
//
//void Timer::start(float durationInSeconds)
//{
//    duration = durationInSeconds;
//    timeUp = false;
//    clock.restart();
//}
//
//void Timer::update()
//{
//    if (clock.getElapsedTime().asSeconds() >= duration)
//    {
//        timeUp = true;
//    }
//}
//
//bool Timer::isTimeUp() const
//{
//    return timeUp;
//}
//
//float Timer::getTimeRemaining() const
//{
//    float timeRemaining = duration - clock.getElapsedTime().asSeconds();
//    return timeRemaining > 0.0f ? timeRemaining : 0.0f;
//}
