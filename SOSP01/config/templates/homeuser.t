Protocol.0=80

DataMod.0=Prioritized

NumNodes=3

Node.2.DownAdaptor.0=FMG.ConductorExt.security.adaptors.EncryptAdaptor

Link.1.Effect.0="secure=1"

Node.1.DownAdaptor.0=FMG.ConductorExt.security.adaptors.DecryptAdaptor
Node.1.DownAdaptor.1=FMG.ConductorExt.adaptors.http.HttpPrioritizer
Node.1.DownAdaptor.2=FMG.ConductorExt.security.adaptors.EncryptAdaptor
Node.1.Requirement.0="InternetEdge==true"

Link.0.Effect.0="secure=1"

Node.0.DownAdaptor.0=FMG.ConductorExt.security.adaptors.DecryptAdaptor
