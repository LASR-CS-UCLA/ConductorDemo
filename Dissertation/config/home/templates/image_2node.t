Protocol.0=1234

NumNodes=2

Node.1.UpAdaptor.0=FMG.ConductorExt.sosp.adaptors.SOSPDecompress power
Node.1.UpAdaptor.1=FMG.ConductorExt.sosp.adaptors.SOSPPower2
Node.1.DownAdaptor.1=FMG.ConductorExt.sosp.adaptors.SOSPPower3
Node.1.DownAdaptor.1=FMG.ConductorExt.sosp.adaptors.SOSPCompress power

Link.1.Effect.0="bw*=4"
Link.0.Effect.0="power_consumption/=10"

Node.0.UpAdaptor.0=FMG.ConductorExt.sosp.adaptors.SOSPPower1
Node.0.UpAdaptor.1=FMG.ConductorExt.sosp.adaptors.SOSPCompress power
Node.0.DownAdaptor.0=FMG.ConductorExt.sosp.adaptors.SOSPDecompress power
Node.0.DownAdaptor.1=FMG.ConductorExt.sosp.adaptors.SOSPPower4
Node.0.Requirement.0="WirelessEdge==true"

Value=-1000
