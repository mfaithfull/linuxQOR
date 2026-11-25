s-indent-less-than (grammar section 6, lines 393-430): the column-conditioned
indent consumer. The exact-space consume loop is provided by the cross-folder
ExactSpaceRunBase; the plain s-indent and the block and flow line-prefix
productions are recognised inline by the probe bases in states/base.
