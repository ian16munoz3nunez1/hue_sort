#include "arm.h"

Arm::Arm(int q1, int q2)
{
    ESP32PWM::allocateTimer(0);

    q_1.setPeriodHertz(50);
    q_2.setPeriodHertz(50);

    q_1.attach(q1, 500, 2400);
    q_2.attach(q2, 500, 2400);
}

Arm::~Arm()
{
}

int* Arm::getPose()
{
    return currentPose;
}

void Arm::setPose(int theta_1, int theta_2)
{
    theta_1 = constrain(theta_1, 0, 120);
    theta_2 = constrain(theta_2, 0, 120);

    q_1.write(theta_1);
    q_2.write(theta_2);

    currentPose[0] = theta_1;
    currentPose[1] = theta_2;
}
