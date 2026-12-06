/**
 * @file
 */

#ifndef ENGINE
#define ENGINE


namespace avialib {
    
    /**
     * @class engine_t
     * @brief Aircraft engine abstraction
     */
    class engine_t{
    	double MAX_THRUST;		///< The maximum force the engine can produce in newtons
	double throttle_setting;	///< Throttle current setting

    public:
    
	/**
	 * @brief Initialization constructor
	 */
	explicit engine_t(double max_thrust);
	

	/**
	 * @brief Returns engine's max thrust.
	 * @return Maximum thrust in newtons.
	 */
	double max_thrust() const;

	/**
	 * @brief Returns the engine's current produced thrust
	 * @return Current thrust in newtons
	 */
	double current_thrust() const;

	/**
	 * @brief Sets the throttle position
	 * @param [in] setting New normalized throttle setting
	 */
	void set_throttle(double setting);
    };

}

#endif
