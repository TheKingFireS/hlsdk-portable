#ifndef LEGACYIOSCOMPAT_H
#define LEGACYIOSCOMPAT_H

#if defined( XASH_LEGACYIOS )

#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <mach/mach_time.h>

#ifdef __cplusplus
extern "C" {
#endif

// iOS 6 has no clock_gettime/CLOCK_MONOTONIC (added in iOS 10)
#ifndef CLOCK_MONOTONIC
#define CLOCK_MONOTONIC 0
#endif
#ifndef CLOCK_REALTIME
#define CLOCK_REALTIME 1
#endif

static inline int clock_gettime( int clk_id, struct timespec *ts )
{
	if( clk_id == CLOCK_REALTIME )
	{
		struct timeval tv;
		gettimeofday( &tv, NULL );
		ts->tv_sec = tv.tv_sec;
		ts->tv_nsec = tv.tv_usec * 1000;
		return 0;
	}
	else
	{
		mach_timebase_info_data_t timebase;
		uint64_t now, ns;
		mach_timebase_info( &timebase );
		now = mach_absolute_time();
		// overflow-safe: split the multiply
		ns = ( now / timebase.denom ) * timebase.numer
		 + ( now % timebase.denom ) * timebase.numer / timebase.denom;
		ts->tv_sec = (time_t)( ns / 1000000000 );
		ts->tv_nsec = (long)( ns % 1000000000 );
		return 0;
	}
}

#ifdef __cplusplus
}
#endif

#endif // XASH_LEGACYIOS
#endif // LEGACYIOSCOMPAT_H
