#ifndef ENGINE
#define ENGINE

/** @class Aircraft engine abstraction */
class engine_t{
    
    /** @brief The maximum force the engine can produce in newtons. */
    double MAX_THRUST;

    /** @brief Throttle current position in percentage. This is what the pilot controls to set the engine thrust. */
    int thr_pos;

public:
    
    /** @brief Initialization constructor */
    engine_t(double max_thrust);

    /** @brief Returns engine's max thrust.
	@param[out] Maximum thrust in newtons.
    */
    double max_thrust();

    /** @brief Returns throttle current position.
	@param[out] Throttle position in percentage.
    */
    int throttle_pos();

    /** @brief Increase throttle by 1 and returns the current value. It won't exceed 100. */
    int throttle_up();

    /** @brief Decrease throttle by 1 and returns the current value. It won't go below 0. */
    int throttle_down();
    
};

#endif
