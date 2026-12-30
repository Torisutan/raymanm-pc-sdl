#ifndef A3X_INT_H
#define A3X_INT_H

#include "GAM/PlayAnim/Interpol/a3x_glob.h"

enum	{ eQX, eQY, eQZ, eQW };

#ifndef	A3X_INT_C

extern	void	fn_v_InitSinTab( void );
extern	signed short	ax_SinTab[];
extern	tdxQuater4		a4_xQuater1;

extern	void			fn_v_ExpandQuat(		tdxQuater4			_a4_xQuatD,
												tdxSShortQuater4	_a4_xQuatS	);

extern	void			fn_v_QuatToMatrix(	tdxMatrix33 _a3a3_xMtx,
											tdxQuater4  _a4_xQuat );

extern	void			fn_v_InterpolQuat(			tdxQuater4				_a4_xQuatD,
													tdxQuater4				_a4_xQuatS1,
													tdxQuater4				_a4_xQuatS2,
													register SEB_xReal		_xT );
extern	void			fn_v_InterpolQuatWithOmega(	tdxQuater4				_a4_xQuatD,
													tdxQuater4				_a4_xQuatS1,
													tdxQuater4				_a4_xQuatS2,
													register SEB_xReal		_xT,
													signed short	_swOmega );

#endif

double fn_xRModulus(float xValue, float xModulus);

#endif
