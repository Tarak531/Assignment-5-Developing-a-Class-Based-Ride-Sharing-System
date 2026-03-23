"Ride Sharing System in GNU Smalltalk style"

Object subclass: Ride [
    | rideID pickupLocation dropoffLocation distance |

    initializeRideID: anID pickup: aPickup dropoff: aDropoff distance: aDistance [
        rideID := anID.
        pickupLocation := aPickup.
        dropoffLocation := aDropoff.
        distance := aDistance.
        ^self
    ]

    rideID [ ^rideID ]
    pickupLocation [ ^pickupLocation ]
    dropoffLocation [ ^dropoffLocation ]
    distance [ ^distance ]

    fare [
        self subclassResponsibility
    ]

    rideType [
        self subclassResponsibility
    ]

    rideDetails [
        ('Ride ID: ', rideID,
         ' | Type: ', self rideType,
         ' | Pickup: ', pickupLocation,
         ' | Dropoff: ', dropoffLocation,
         ' | Distance: ', distance printString,
         ' | Fare: $', self fare printString) displayNl.
    ]
]

Ride subclass: StandardRide [
    fare [
        ^2.5 + (self distance * 1.2)
    ]

    rideType [
        ^'Standard'
    ]
]

Ride subclass: PremiumRide [
    fare [
        ^5.0 + (self distance * 2.4)
    ]

    rideType [
        ^'Premium'
    ]
]

Object subclass: Driver [
    | driverID name rating assignedRides |

    initializeDriverID: anID name: aName rating: aRating [
        driverID := anID.
        name := aName.
        rating := aRating.
        assignedRides := OrderedCollection new.
        ^self
    ]

    addRide: aRide [
        assignedRides add: aRide.
    ]

    getDriverInfo [
        '===== Driver Information =====' displayNl.
        ('Driver ID: ', driverID) displayNl.
        ('Name: ', name) displayNl.
        ('Rating: ', rating printString) displayNl.
        ('Completed/Assigned Rides: ', assignedRides size printString) displayNl.
        assignedRides do: [:each |
            ('  - ', each rideID, ' (', each rideType, ')') displayNl
        ].
    ]
]

Object subclass: Rider [
    | riderID name requestedRides |

    initializeRiderID: anID name: aName [
        riderID := anID.
        name := aName.
        requestedRides := OrderedCollection new.
        ^self
    ]

    requestRide: aRide [
        requestedRides add: aRide.
    ]

    viewRides [
        '===== Rider Information =====' displayNl.
        ('Rider ID: ', riderID) displayNl.
        ('Name: ', name) displayNl.
        ('Ride History: ', requestedRides size printString, ' ride(s)') displayNl.
        requestedRides do: [:each |
            ('  - ', each rideID,
             ' from ', each pickupLocation,
             ' to ', each dropoffLocation) displayNl
        ].
    ]
]

| rides driver rider totalFare |

rides := OrderedCollection new.
rides add: ((StandardRide new)
    initializeRideID: 'R101' pickup: 'Campus' dropoff: 'Airport' distance: 8.5).
rides add: ((PremiumRide new)
    initializeRideID: 'R102' pickup: 'Downtown' dropoff: 'Hotel' distance: 5.0).
rides add: ((StandardRide new)
    initializeRideID: 'R103' pickup: 'Library' dropoff: 'Mall' distance: 3.2).

driver := (Driver new)
    initializeDriverID: 'D201' name: 'Alex Johnson' rating: 4.9.
rider := (Rider new)
    initializeRiderID: 'U301' name: 'Maya Patel'.

rides do: [:each |
    driver addRide: each.
    rider requestRide: each
].

'===== Ride Sharing System: Polymorphism Demo =====' displayNl.
'' displayNl.
rides do: [:each | each rideDetails ].
'' displayNl.

totalFare := 0.
rides do: [:each | totalFare := totalFare + each fare ].
('Total Fare for All Rides: $', totalFare printString) displayNl.
'' displayNl.

driver getDriverInfo.
'' displayNl.
rider viewRides.
