Protocol.0=80

DataMod.0=Prioritized

NumNodes=4

#Node.3.DownAdaptor.0=FMG.ConductorExt.security.adaptors.EncryptAdaptor

#Link.2.Effect.0="secure=1"

#Node.2.DownAdaptor.0=FMG.ConductorExt.security.adaptors.DecryptAdaptor
Node.2.DownAdaptor.0=FMG.ConductorExt.adaptors.http.HttpPrioritizer
Node.2.Requirement.0="InternetEdge==true"

#Node.1.DownAdaptor.0=FMG.ConductorExt.security.adaptors.EncryptAdaptor

#Link.0.Effect.0="secure=1"

#Node.0.DownAdaptor.0=FMG.ConductorExt.security.adaptors.DecryptAdaptor
