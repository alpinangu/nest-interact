#  This file is part of NEST Interact.
#  Copyright (C) 2026 The NEST Initiative
# 
#  NEST Interact is free software: you can redistribute it and/or modify it under
#  the terms of the GNU General Public License as published by the Free
#  Software Foundation, either version 3 of the License, or (at your option)
#  any later version.
#
#  NEST Interact is distributed in the hope that it will be useful, but WITHOUT ANY
#  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
#  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License along
#  with NEST Interact. If not, see <https://www.gnu.org/licenses/>.

"""Helper for an environment application with one continuous output and input."""

from .pyinteract import Setup


class Environment:
    """Set up an environment application in one call.

    Creates the :class:`Setup`, reads ``timestep`` from the configuration,
    publishes and maps one continuous output port and one continuous input
    port, and creates the :class:`Runtime`.

    Iterating over the object yields the current simulation time and then
    advances the simulation by one step. The iteration does not stop on its
    own: end the loop yourself, for example with ``itertools.takewhile``, and
    call :meth:`finalize` afterwards. Attributes not defined here, such as
    ``time``, ``tick``, ``finalize`` and ``comm``, are those of the
    underlying :class:`Runtime`.

    Parameters
    ----------
    out : numpy.ndarray
        Contiguous ``double`` buffer sent through the output port. Write new
        values into it before each step.
    readout : numpy.ndarray
        Contiguous ``double`` buffer that receives data from the input port.
    out_port_name : str, optional
        Name of the output port in the configuration. Default ``"out"``.
    in_port_name : str, optional
        Name of the input port in the configuration. Default ``"in"``.
    argv : list of str, optional
        Command-line arguments passed to MPI. Default ``sys.argv``.

    Attributes
    ----------
    timestep : float
        Simulation step, in seconds, from the configuration variable
        ``timestep``.
    runtime : Runtime
        The underlying runtime.

    Examples
    --------
    >>> out = np.zeros(1)
    >>> readout = np.zeros(1)
    >>> env = interact.Environment(out, readout)
    >>> for t in itertools.takewhile(lambda t: t < stoptime, env):
    ...     out[0] = observe()
    ...     act(readout[0])
    >>> env.finalize()
    """

    def __init__(self, out, readout, out_port_name="out", in_port_name="in", argv=None):
        self.out = out
        self.readout = readout

        setup = Setup(argv)
        self.timestep = float(setup.config("timestep"))

        out_port = setup.publishContOutput(out_port_name)
        out_port.map(self.out)

        in_port = setup.publishContInput(in_port_name)
        in_port.map(self.readout)

        self.runtime = setup.runtime(self.timestep)

    def __iter__(self):
        return iter(self.runtime)

    def __getattr__(self, name):
        if name == "runtime":
            raise AttributeError(name)
        return getattr(self.runtime, name)