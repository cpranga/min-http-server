const std = @import("std");

pub const http = @import("http.zig");
pub const router = @import("router.zig");
pub const server = @import("server.zig");
pub const request = @import("request.zig");
pub const response = @import("response.zig");

// Common handler type
pub const HandlerFn = *const fn (req: *Request, res: *Response) HandlerError!void;

// Core structs
pub const Request = request.Request;
pub const Response = response.Response;
pub const Route = router.Route;
pub const Server = server.Server;

pub const HandlerError = error{Unhandled};
